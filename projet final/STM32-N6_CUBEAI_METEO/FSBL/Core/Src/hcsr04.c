/**
  ******************************************************************************
  * @file    hcsr04.c
  * @brief   Capteur ultrason HC-SR04 - mesure de la duree de l'impulsion ECHO
  *          avec le compteur de cycles CPU (DWT->CYCCNT), en polling.
  *
  *  Principe :
  *   1. impulsion de 10 us sur TRIG
  *   2. le capteur emet 8 impulsions a 40 kHz
  *   3. ECHO passe a 1 pendant le temps aller-retour du son
  *   4. distance (cm) = duree (us) * 0.0343 / 2  ~= duree (us) / 58
  ******************************************************************************
  */
#include "hcsr04.h"
#include <stddef.h>

#define HCSR04_TIMEOUT_US   30000U    /* 30 ms ~ 5 m aller-retour */

static uint32_t s_cycles_per_us = 1U;

/* ---------------------- compteur de cycles CPU -------------------------- */
static void dwt_init(void)
{
  DCB->DEMCR |= DCB_DEMCR_TRCENA_Msk;    /* active le bloc DWT          */
  DWT->CYCCNT = 0U;
  DWT->CTRL  |= DWT_CTRL_CYCCNTENA_Msk;  /* demarre le compteur cycles  */
  s_cycles_per_us = HAL_RCC_GetCpuClockFreq() / 1000000U;
  if (s_cycles_per_us == 0U) { s_cycles_per_us = 1U; }
}

static void delay_us(uint32_t us)
{
  uint32_t start = DWT->CYCCNT;
  uint32_t ticks = us * s_cycles_per_us;
  while ((DWT->CYCCNT - start) < ticks) { }
}

/* --------------------------------- API ----------------------------------- */
void HCSR04_Init(void)
{
  GPIO_InitTypeDef g = {0};

  __HAL_RCC_GPIOF_CLK_ENABLE();   /* A0 = PF5  (TRIG) */
  __HAL_RCC_GPIOC_CLK_ENABLE();   /* A1 = PC10 (ECHO) */

  /* TRIG : sortie push-pull, au repos a 0 */
  HAL_GPIO_WritePin(HCSR04_TRIG_PORT, HCSR04_TRIG_PIN, GPIO_PIN_RESET);
  g.Pin   = HCSR04_TRIG_PIN;
  g.Mode  = GPIO_MODE_OUTPUT_PP;
  g.Pull  = GPIO_NOPULL;
  g.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(HCSR04_TRIG_PORT, &g);

  /* ECHO : entree, tiree a 0 si rien n'est branche */
  g.Pin  = HCSR04_ECHO_PIN;
  g.Mode = GPIO_MODE_INPUT;
  g.Pull = GPIO_PULLDOWN;
  HAL_GPIO_Init(HCSR04_ECHO_PORT, &g);

  dwt_init();
}

int32_t HCSR04_ReadCm(float *distance_cm)
{
  uint32_t t_start, t_rise, t_fall;
  uint32_t timeout = HCSR04_TIMEOUT_US * s_cycles_per_us;

  if (distance_cm == NULL) { return -1; }

  /* 0. Au repos, ECHO doit etre a 0 (sinon cablage / pont diviseur faux) */
  if (HAL_GPIO_ReadPin(HCSR04_ECHO_PORT, HCSR04_ECHO_PIN) == GPIO_PIN_SET) { return -3; }

  /* 1. Impulsion TRIG de 10 us */
  HAL_GPIO_WritePin(HCSR04_TRIG_PORT, HCSR04_TRIG_PIN, GPIO_PIN_SET);
  delay_us(10U);
  HAL_GPIO_WritePin(HCSR04_TRIG_PORT, HCSR04_TRIG_PIN, GPIO_PIN_RESET);

  /* 2. Attente du front montant de ECHO */
  t_start = DWT->CYCCNT;
  while (HAL_GPIO_ReadPin(HCSR04_ECHO_PORT, HCSR04_ECHO_PIN) == GPIO_PIN_RESET)
  {
    if ((DWT->CYCCNT - t_start) > timeout) { return -1; }   /* pas de reponse */
  }
  t_rise = DWT->CYCCNT;

  /* 3. Attente du front descendant de ECHO */
  while (HAL_GPIO_ReadPin(HCSR04_ECHO_PORT, HCSR04_ECHO_PIN) == GPIO_PIN_SET)
  {
    if ((DWT->CYCCNT - t_rise) > timeout) { return -2; }    /* hors portee */
  }
  t_fall = DWT->CYCCNT;

  /* 4. Conversion duree -> distance */
  *distance_cm = ((float)(t_fall - t_rise) / (float)s_cycles_per_us) / 58.0f;
  return 0;
}
