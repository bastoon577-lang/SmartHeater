#ifndef __HAL_UTILS__
#define __HAL_UTILS__

#include <ESP8266WiFi.h>
#include <Arduino.h>

//< Define des In/Out
#define GPIO_DMD_RESET            0                     // GPIO du bouton Reset
#define GPIO_POWER_RELAY          1                     // GPIO de pilotage du relais
#define GPIO_LED_IHM              2                     // GPIO de la LED
#define GPIO_DMD_FORCE            3                     // GPIO du bouton de forçage manuel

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

/**
 * \fn void hal_toggle_led(void)
 * \brief Fonction permettant de toggle l'état de la LED
 */
void hal_toggle_led(void);

#endif
