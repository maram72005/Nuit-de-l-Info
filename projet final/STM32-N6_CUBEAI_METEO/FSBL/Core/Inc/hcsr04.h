/**
  ******************************************************************************
  * @file    hcsr04.h
  * @brief   Capteur ultrason HC-SR04 (mesure de distance) - polling
  *          Connecteur ARDUINO analogique CN4 (UM3417 table 17) :
  *          TRIG : A0 (CN4 broche 1) = PF5  -> sortie
  *          ECHO : A1 (CN4 broche 2) = PC10 -> entree (via pont diviseur !)
  *          Les broches A0-A5 sont utilisees ici en GPIO numerique 3,3 V.
  ******************************************************************************
  */
#ifndef HCSR04_H
#define HCSR04_H

#include "main.h"
#include <stdint.h>

#define HCSR04_TRIG_PORT   GPIOF          /* A0 */
#define HCSR04_TRIG_PIN    GPIO_PIN_5
#define HCSR04_ECHO_PORT   GPIOC          /* A1 */
#define HCSR04_ECHO_PIN    GPIO_PIN_10

void    HCSR04_Init(void);
/* Retour : 0 OK, -1 capteur ne repond pas, -2 hors portee (> ~4 m),
            -3 ECHO deja a 1 avant la mesure (cablage) */
int32_t HCSR04_ReadCm(float *distance_cm);

#endif /* HCSR04_H */
