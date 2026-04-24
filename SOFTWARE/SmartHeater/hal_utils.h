#ifndef __HAL_UTILS__
#define __HAL_UTILS__

#include <ESP8266WiFi.h>
#include <Arduino.h>

//< Define des In/Out
#define UART                      Serial                // Communication DBG
#define GPIO_DMD_FORCE            0                     // GPIO du bouton de forçage manuel
#define GPIO_POWER_RELAY          1                     // GPIO de pilotage du relais
#define GPIO_DMD_RESET            2                     // GPIO du bouton Reset

/**
 * \fn void hal_init(void)
 * \brief Fonction permettant d'initialiser la HAL
 */
void hal_init(void);

/**
 * \fn void hal_disable_interrupt(void)
 * \brief Fonction permettant de désactiver les interruptions
 */
void hal_disable_interrupt(void);

/**
 * \fn void hal_enable_interrupt(void)
 * \brief Fonction permettant d'activer les interruptions
 */
void hal_enable_interrupt(void);

/**
 * \fn bool hal_get_reboot(void)
 * \brief Fonction permettant de lire l'état de la GPIO de Reboot
 * \return
 *        L'état de la GPIO Reboot
 */
bool hal_get_reboot(void);

/**
 * \fn bool hal_get_force(void)
 * \brief Fonction permettant de lire l'état de la GPIO de Forçage manuel
 * \return
 *        L'état de la GPIO Force
 */
bool hal_get_force(void);

/**
 * \fn void hal_set_heater(void)
 * \brief Fonction permettant de mettre sous tension le ballon
 */
void hal_set_heater(void);

/**
 * \fn void hal_clear_heater(void)
 * \brief Fonction permettant de mettre hors tension le ballon
 */
void hal_clear_heater(void);


#endif
