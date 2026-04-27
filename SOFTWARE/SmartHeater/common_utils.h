#ifndef __COMMON_UTILS__
#define __COMMON_UTILS__

#include <stdint.h>

#include "hal_utils.h"

//< MACRO de version logicielle
#define V_LOGICIEL                "v0.1"                // Version Logicielle

//< MACRO du Mode Access Point
#define AP_SSID                   "SmartHeater"         // SSID SmartCharger Access Point
#define AP_PASS                   AP_SSID               // Password SmartCharger Access Point
#define AP_CHANNEL                0                     // Channel SmartCharger Access Point
#define AP_VISIBILITE             false                 // Visibilite SmartCharger Access Point
#define AP_MAX_CONN               1                     // Nombre de connexion SmartCharger Access Point
#define AP_TCP_PORT               8082                  // Port TCP SmartCharger Access Point

//< Define des Timeout
#define TIMEOUT_SCAN_NETWORK      300000                // Temps de scrutation des réseaux Wifi disponibles (5 Minutes)
#define TIMEOUT_REBOOT            1000                  // Temps d'anti-rebond pour le reboot (1 Seconde)
#define TIMEOUT_LED_LENT          500                   // Clignotement lent de la LED
#define TIMEOUT_LED_RAPI          50                    // Clignotement rapide de la LED

//< Structure de Configurations fonctionnelles figées (Configurable uniquement à la configuration de l'équippement)
typedef struct
{
  char                  Hostname[65];                   // Hostname
  char                  SmSsid[33];                     // SSID
  char                  SmPass[65];                     // Password
  uint8_t               address[4];                     // Adresse IP Static
  uint8_t               subnet[4];                      // Masque de sous reseau
  uint8_t               gateway[4];                     // Passerelle
  uint16_t              port;                           // Port de service Web
  uint16_t              portWs;                         // Port de service WebSocket
  uint8_t               is_configured         : 1;      // Bitfield indiquant que l'équippement est configuré
  uint8_t               is_wifi_network_used  : 1;      // Bitfield indiquant un accrochage sur une borne Wifi
  uint8_t               RUF                   : 6;      // Reservé Usage Future
  uint16_t              heater_power;                   // Puissance électrique du ballon
} STATIC_CONF_FIELDS_t;

//< Structure de Configurations du Module TIC figées (Configurable uniquement à la configuration de l'équippement)
typedef struct
{
  char                  ip_or_hostname[65];             // IP ou Hostname du Module TIC
  uint16_t              portWs;                         // Port de service WebSocket du Module TIC 
} TIC_CONF_FIELDS_t;

//< Structure de Configurations fonctionnelles qui peuvent evoluer dans le temps (Configurable à la volé dans l'onglet d'exploitation)
typedef struct
{
  uint8_t  threshold;                                   // Seuil de coupure 1
  uint16_t off_peak_hours                     :1;       // Alimentation en heures creuses autorisée (1 : Heures creuses)
  uint16_t theme                              :1;       // Thème (0 : foncé / 1 : clair)
  uint16_t force                              :1;       // Forçage (0 : Auto / 1 : Forcé)
  uint16_t RUF                                :13;      // Réservé Usage Futures
} VOLATILE_CONF_FIELDS_t;

//< Structure des données TIC extraites au travers du Module TIC et du service WebSocket
typedef struct
{
  uint8_t iinst;                                        // Intensite absorbé (Monophasé)
  uint16_t papp;                                        // Puissance apparente absorbée
  char ptec[5];                                         // Tarif actuel (HC.. ou HP..)
} TIC_DATA_t;

//< Enumération des états d'alimentation du ballon
typedef enum 
{
  power_state_inactive            = 10,
  power_state_check               = 20,
  power_state_active              = 21,
  power_state_default             = 30,
  power_state_force               = 40
}POWER_STATE_e;

//< Structure de paramètres de charge VE
typedef struct
{
  POWER_STATE_e state;                                  // Etat d'alimentation
  uint8_t solar_power;                                  // Pourcentage de puisement solaire
} POWER_PARAMETERS_t;

//< Enumération des types de sauvegardes en mémoire EEPROM
enum EepromDataType {
  EEPROM_STATIC_CFG,                                    // Configuration des données STATIC
  EEPROM_VOLATILE_CFG,                                  // Configuration des données VOLATILE
  EEPROM_TIC_CFG                                        // Configuration du Module TIC
};

#endif
