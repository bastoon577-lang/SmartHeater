#include "sm_heater_utils.h"
#include "websocket_utils.h"
#include "common_utils.h"

//< Déclaration des variables globales
static TIC_DATA_t tic_data;
static HEATER_t heater;

/*
 * **************************************************************************************
 *                    Fonctions privées de Gestion du SmartHeater
 * **************************************************************************************
 */
 /**
 * \fn uint16_t sm_init_papp_average(void)
 * \brief Fonction permettant d'initialiser le vecteur papp
 */
static void sm_init_papp_average(void) {
  // Suppression du vecteur complet
  for(uint8_t i=0;i<PAPP_SIZE_MOY;i++)
    heater.papp[i] = 0xFFFF;
  heater.papp_index = 0;                                        // Initialisation de l'index courant
}

/**
 * \fn uint16_t sm_heater_compute_papp_mean(void)
 * \brief Fonction permettant le calcul de la moyenne glissante de PAPP
 * \return
 *    La moyenne arrondie sur un uint16_t
 */
static uint16_t sm_heater_compute_papp_average(void) {
  uint32_t sum = 0;
  for(uint8_t elem = 0; elem < PAPP_SIZE_MOY; elem++)
    sum += heater.papp[elem];
  return (uint16_t)(sum/PAPP_SIZE_MOY);
}

/**
 * \fn void sm_heater_update_papp(uint16_t value)
 * \brief Fonction permettant l'ajout d'une nouvelle valeur PAPP dans le vecteur PAPP Moyen
 * \param in, la valeur PAPP à intégrer
 */
static void sm_heater_update_papp(uint16_t value) {
  heater.papp[heater.papp_index++] = tic_data.papp;             // Ajout du nouvel élément PAPP
  if (heater.papp_index >= PAPP_SIZE_MOY)                       // Gestion d'overflow
    heater.papp_index = 0;
}

/**
 * \fn void sm_heater_manage_tic_connection(uint8_t *try_connexions)
 * \brief Fonction permettant la gestion de connexion de la WS au Module TIC
 * \param out, le pointeur du nombre de tentatives de connexions
 */
static void sm_heater_manage_tic_connection(uint8_t *try_connexions) {
  static bool connexion_flag = false;
  
  if(ws_client_is_connected()) {                              // Si la connexion est établie
    *try_connexions = 0;                                      // Réinitialisation du nombre de tentatives
    return;                                                   // Echappement
  }
  
  if(connexion_flag) {
    ws_client_disconnect_from_tic_module();
    connexion_flag = false;
  } else {
    ws_client_connect_on_tic_module(&tic_data);
    connexion_flag = true;
    *try_connexions+=1;
    if(*try_connexions > NB_LIMIT_TRY_CONNEXIONS)
      *try_connexions = NB_LIMIT_TRY_CONNEXIONS + 1;          // Maintien du nombre de tentatives de reconnexions (éviter l'overflow)
  }
}

/**
 * \fn void sm_heater_update_hc_state(void)
 * \brief Fonction permettant la gestion de l'alimenation en Heures Creuses
 *        au travers de la connexion WS au Module TIC
 */
static void sm_heater_update_hc_state(void) { 
  if(!heater.volatile_conf->off_peak_hours) {               // Aucune configuration d'alimentation en heure creuse effective ?
    heater.is_hc_active = 0;                                // Réinitialisation du flag (Ce cas ne doit pas arriver)
    return;                                                 // Echappement
  }

  if(!ws_client_is_connected())                             // Pas de connexion effective
    return;                                                 // Echappement
  
  if(!memcmp(tic_data.ptec,"HC..",4))                       // Heures creuses en cours...
    heater.is_hc_active = 1;                                // L'alimentation est autorisée
  
  if(!memcmp(tic_data.ptec,"HP..",4))                       // Heures pleines en cours...
    heater.is_hc_active = 0;                                // L'alimentation n'est pas autorisée
}

/**
 * \fn void sm_heater_process(uint8_t *try_connexions)
 * \brief Fonction permettant la gestion de l'alimentation du ballon avec les données issues du Module TIC au travers du réseau. 
 *        Cette méthode permet un asservissement dynamique de la puissance de charge du VE en fonction 
 *        de la puissance instantanée du réseau électrique.
 * \param out, le pointeur du nombre de tentatives de connexions
 */
static void sm_heater_process(uint8_t *try_connexions) {
  static unsigned long timer_scrut_heater_process = millis();
  static unsigned long timer_scrut_ws_connexion = millis();
  
  // Gestion de connexion avec la WS du Module TIC
  unsigned long time_to_scrut = 
                (*try_connexions>NB_LIMIT_TRY_CONNEXIONS)?TIMEOUT_SCRUT_WS_TIC_LONG:TIMEOUT_SCRUT_WS_TIC_FAST;
  if(millis() - timer_scrut_ws_connexion >= time_to_scrut) {
    sm_heater_manage_tic_connection(try_connexions);
    timer_scrut_ws_connexion = millis();
  }

  bool ws_ok      = ws_client_is_connected();
  bool force_flag = (heater.volatile_conf->force ||             // Un foçage logiciel est actif
                     heater.is_hc_active ||                     // Les heures creuses sont actives
                     hal_get_force());                          // Un forçage matériel est actif

  sm_heater_update_hc_state();                                  // Vérification des HP/HC

  if(millis() - timer_scrut_heater_process < 
     TIMEOUT_HEATER_PROCESS)
    return;                                                     // Echappement
    
  timer_scrut_heater_process = millis();

  sm_heater_update_papp(tic_data.papp);                         // Mise à jour du vecteur PAPP Moyen
  uint16_t papp_moy = sm_heater_compute_papp_average();         // Calcul de PAPP Moyen

  uint16_t stop_threshold = 
      ((100 - (uint16_t)heater.volatile_conf->threshold) *
       heater.static_conf->heater_power) / 100;                 // Calcul du seuil

  POWER_STATE_e next_state = heater.parameters.state;

  if (force_flag) {                                             // Priorité 1 (Forçage)
    next_state = power_state_force;
  } else if (!ws_ok) {                                          // Priorité 2 (Perte de communication TIC)
    next_state = power_state_default;
  } else {                                                      // Priorité 3 (Gestion de régulation)
    switch (heater.parameters.state)
    {
      case power_state_default:
        sm_init_papp_average();                                 // Réinitialisation du vecteur PAPP
        next_state = power_state_inactive;                      // Recallage propre à la reconnexion
        break;

      /*
       * Le compteur Linky ne fournit plus d'énergie, les PV ont pris le relais.
       *      -> Tentative de mise sous tension du ballon d'eau chaude afin de vérifier les conséquences.
       */
      case power_state_inactive:
        if (papp_moy == 0) {
          sm_init_papp_average();                               // Réinitialisation du vecteur PAPP
          next_state = power_state_check;                       // Passage en mode check
        }
        break;

      /*
       * Le compteur Linky fournie plus une énergie instantanée supérieure au seuil positionné.
       *      -> Mise hors tension du ballon d'eau chaude
       * Le compteur Linky fournie une puissance moyenne inférieure au seuil positionné.
       *      -> Passage en mode d'exploitation normal
       */
      case power_state_check:
        if (tic_data.papp > stop_threshold) {
          sm_init_papp_average();                               // Réinitialisation du vecteur PAPP
          next_state = power_state_inactive;                    // Passage en mode inactif
        } else if (papp_moy < stop_threshold) {
          next_state = power_state_active;                      // Passage en mode normal
        }
        break;

      /*
       * Le seuil minimal de puissance solaire est atteint, les PV ne fournissent pas assez ou des équippements consomment
       *      -> Mise hors tension du ballon d'eau chaude
       */
      case power_state_active:
        if (papp_moy > stop_threshold) {
          sm_init_papp_average();                               // Réinitialisation du vecteur PAPP
          next_state = power_state_inactive;                    // Passage en mode inactif
        }
        break;

      case power_state_force:
      default:
        sm_init_papp_average();                                 // Réinitialisation du vecteur PAPP
        next_state = power_state_inactive;                      // Passage en mode inactif
        break;
    }  
  }

  // Application de l'état
  if (next_state != heater.parameters.state)
    heater.parameters.state = next_state;

  // Action associées à l'état
  switch (heater.parameters.state) {
    case power_state_active:
    case power_state_force:
    case power_state_check:
      heater.is_power_active = 1;
      break;
      
    case power_state_inactive:
    case power_state_default:
    default:
      heater.is_power_active = 0;
      break;
  }

  // Calcul de la puissance solaire associée
  int16_t solar_power =
      (heater.static_conf->heater_power - tic_data.papp) /
      (heater.static_conf->heater_power / 100);
  heater.parameters.solar_power = (solar_power < 0) ? 0 : solar_power;

  // Envois par WS
  ws_server_send_broadcast();
}

/*
 * **************************************************************************************
 *                    Fonctions publiques de Gestion du SmartHeater
 * **************************************************************************************
 */
/**
 * \fn void sm_heater_init(STATIC_CONF_FIELDS_t *static_conf, VOLATILE_CONF_FIELDS_t *volatile_conf)
 */
void sm_heater_init(STATIC_CONF_FIELDS_t *static_conf, VOLATILE_CONF_FIELDS_t *volatile_conf) {
  ws_server_set_power_parameters(&heater.parameters);
  heater.volatile_conf = volatile_conf;
  heater.static_conf = static_conf;
  sm_init_papp_average();
}

/**
 * \fn void sm_heater_handler(void)
 */
void sm_heater_handler(void) {
  static uint8_t try_connexions;
  
  sm_heater_process(&try_connexions);

  // Pilotage de l'alimentation du ballon
  if(heater.is_power_active)
    hal_set_heater();
  else
    hal_clear_heater();
}
