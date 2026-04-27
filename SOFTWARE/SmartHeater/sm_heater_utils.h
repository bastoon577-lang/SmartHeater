#ifndef __SMART_CHARGER_UTILS__
#define __SMART_CHARGER_UTILS__

#include "common_utils.h"

//< Defines des TIMEOUT
#define TIMEOUT_SCRUT_WS_TIC_LONG 30000     // Temps de scrutation long de l'état de connexion WS Module TIC
#define TIMEOUT_SCRUT_WS_TIC_FAST 6000      // Temps de scrutation rapide de l'état de connexion WS Module TIC

//< Defines autres
#define NB_LIMIT_TRY_CONNEXIONS   2         // Nombre d'essais de connexions avant passage en charge dégradée
#define TIMEOUT_HEATER_PROCESS    1000      // Temps de scrutation de la boucle principale de gestion
#define PAPP_SIZE_MOY             60        // Profondeur de PAPP Moyen

//< Structure de données SmartHeater
typedef struct
{
  VOLATILE_CONF_FIELDS_t *volatile_conf;    // Pointeur sur les données VOLATILE_CONF_FIELDS_t
  STATIC_CONF_FIELDS_t *static_conf;        // Pointeur vers la structure STATIC_CONF_FIELDS_t
  POWER_PARAMETERS_t parameters;            // Paramètres d'alimentation du ballon d'eau chaude
  uint16_t papp[PAPP_SIZE_MOY];             // Vecteur de données PAPP
  uint8_t papp_index;                       // Index courant dans le vecteur PAPP
  uint8_t is_power_active      :1;          // Bitfield d'état d'alimentation du chauffe eau
  uint8_t is_hc_active         :1;          // Bitfield d'heures creuses en cours...
  uint8_t RUF                  :6;          // Réservé Usage Futur
} HEATER_t;

/**
 * \fn void sm_charger_init(STATIC_CONF_FIELDS_t *static_conf, VOLATILE_CONF_FIELDS_t *volatile_conf)
 * \brief Fonction permettant d'initialiser le service HEATER
 * \param in, le pointeur vers la structure STATIC_CONF_FIELDS_t
 * \param in, le pointeur vers la structure VOLATILE_CONF_FIELDS_t
 */
void sm_heater_init(STATIC_CONF_FIELDS_t *static_conf, VOLATILE_CONF_FIELDS_t *volatile_conf);

/**
 * \fn void sm_charger_handler(void)
 * \brief Handler du service HEATER à appeler régulièrement
 */
void sm_heater_handler(void);

#endif
