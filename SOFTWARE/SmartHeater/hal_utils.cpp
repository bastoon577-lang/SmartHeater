#include "hal_utils.h"

/**
 * \fn void hal_init(void)
 */
void hal_init(void) {
  pinMode(GPIO_DMD_RESET,INPUT_PULLUP);                       // Déclaration de l'entrée GPIO de Reboot
  pinMode(GPIO_DMD_FORCE,INPUT_PULLUP);                       // Déclaration de l'entrée GPIO de forçage
  pinMode(GPIO_POWER_RELAY,OUTPUT);                           // Déclaration de la sortie Relais
  pinMode(GPIO_LED_IHM,OUTPUT);                               // Déclaration de la LED
}

/**
 * \fn void hal_disable_interrupt(void)
 */
void hal_disable_interrupt(void) {
  noInterrupts();
}

/**
 * \fn void hal_enable_interrupt(void)
 */
void hal_enable_interrupt(void) {
  interrupts();
}

/**
 * \fn bool hal_get_reboot(void)
 */
bool hal_get_reboot(void) {
  return digitalRead(GPIO_DMD_RESET);
}

/**
 * \fn bool hal_get_force(void)
 */
bool hal_get_force(void) {
  return !digitalRead(GPIO_DMD_FORCE);
}

/**
 * \fn void hal_set_heater(void)
 */
void hal_set_heater(void) {
  digitalWrite(GPIO_POWER_RELAY,HIGH);
}

/**
 * \fn void hal_clear_heater(void)
 */
void hal_clear_heater(void) {
  digitalWrite(GPIO_POWER_RELAY,LOW);
}

/**
 * \fn void hal_toggle_led(void)
 */
void hal_toggle_led(void) {
  digitalWrite(GPIO_LED_IHM,!digitalRead(GPIO_LED_IHM));              // Toggle de la LED
}
