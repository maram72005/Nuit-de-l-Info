/**
  ******************************************************************************
  * @file    lora_app.c
  * @brief   Pilote applicatif LoRa-E5 (AT) - polling HAL_UART
  ******************************************************************************
  */
#include "lora_app.h"
#include <stdio.h>
#include <string.h>

#define LORA_TX_TIMEOUT_MS     500U
#define LORA_AT_TIMEOUT_MS     1000U
#define LORA_MSG_TIMEOUT_MS    15000U   /* emission + fenetres RX1/RX2 */
#define LORA_JOIN_TIMEOUT_MS   20000U
#define LORA_JOIN_RETRY_MS     10000U
#define LORA_RX_BUF_SIZE       512U

/* EU868 : DR0=SF12 (portee max), DR3=SF9, DR5=SF7 (portee min).
   DR3 a ete valide : la trame est recue par 2 passerelles TTN.      */
#define LORA_DR_CMD            "AT+DR=DR3\r\n"

static UART_HandleTypeDef *s_huart = NULL;
static char s_rx[LORA_RX_BUF_SIZE];

/* ----------------------------- UART / AT ------------------------------- */
static void lora_flush_rx(void)
{
  uint8_t c;
  __HAL_UART_CLEAR_FLAG(s_huart, UART_CLEAR_OREF | UART_CLEAR_FEF | UART_CLEAR_NEF);
  while (HAL_UART_Receive(s_huart, &c, 1U, 0U) == HAL_OK) { }
}

static LoRa_Status_t lora_wait_for(const char *expect, uint32_t timeout_ms)
{
  uint32_t t0 = HAL_GetTick();
  size_t n = 0U;
  uint8_t c;

  s_rx[0] = '\0';
  while ((HAL_GetTick() - t0) < timeout_ms)
  {
    if (HAL_UART_Receive(s_huart, &c, 1U, 10U) != HAL_OK) { continue; }
    if (n < (LORA_RX_BUF_SIZE - 1U)) { s_rx[n++] = (char)c; s_rx[n] = '\0'; }
    if (c != '\n') { continue; }

    if (strstr(s_rx, expect) != NULL)                 { return LORA_OK; }
    if (strstr(s_rx, "Joined already") != NULL)       { return LORA_OK; }
    if ((strstr(s_rx, "Join failed") != NULL) ||
        (strstr(s_rx, "join network first") != NULL)) { return LORA_ERR_NOT_JOINED; }
    if ((strstr(s_rx, "No free channel") != NULL) ||
        (strstr(s_rx, "DR error") != NULL)            ||
        (strstr(s_rx, "Length error") != NULL))       { return LORA_ERR_BUSY; }
    if (strstr(s_rx, "ERROR") != NULL)                { return LORA_ERR_UART; }
  }
  return LORA_ERR_TIMEOUT;
}

LoRa_Status_t LoRa_SendCmd(const char *cmd, const char *expect, uint32_t timeout_ms)
{
  LoRa_Status_t st;
  size_t len;

  if ((s_huart == NULL) || (cmd == NULL) || (expect == NULL)) { return LORA_ERR_PARAM; }

  lora_flush_rx();
  if (HAL_UART_Transmit(s_huart, (const uint8_t *)cmd, (uint16_t)strlen(cmd),
                        LORA_TX_TIMEOUT_MS) != HAL_OK)
  {
    return LORA_ERR_UART;
  }
  st  = lora_wait_for(expect, timeout_ms);
  len = strlen(s_rx);
  printf("[LoRa] > %s[LoRa] < %s%s", cmd, (len > 0U) ? s_rx : "(rien)",
         ((len > 0U) && (s_rx[len - 1U] == '\n')) ? "" : "\r\n");
  return st;
}

LoRa_Status_t LoRa_Init(UART_HandleTypeDef *huart)
{
  if (huart == NULL) { return LORA_ERR_PARAM; }
  s_huart = huart;
  HAL_Delay(100U);
  return LoRa_SendCmd("AT\r\n", "+AT: OK", LORA_AT_TIMEOUT_MS);
}

LoRa_Status_t LoRa_Join(uint32_t max_tries)
{
  LoRa_Status_t st;
  uint32_t i;

  st = LoRa_SendCmd("AT+MODE=LWOTAA\r\n", "+MODE: LWOTAA", LORA_AT_TIMEOUT_MS);
  if (st != LORA_OK) { return st; }

  for (i = 0U; i < max_tries; i++)
  {
    printf("[LoRa] JOIN tentative %lu/%lu...\r\n", (unsigned long)(i + 1U), (unsigned long)max_tries);
    st = LoRa_SendCmd("AT+JOIN\r\n", "+JOIN: Done", LORA_JOIN_TIMEOUT_MS);
    if ((st == LORA_OK) && (strstr(s_rx, "Join failed") == NULL))
    {
      printf("[LoRa] Reseau TTN rejoint\r\n");
      (void)LoRa_SendCmd("AT+ADR=OFF\r\n", "+ADR:", LORA_AT_TIMEOUT_MS);
      (void)LoRa_SendCmd(LORA_DR_CMD, "+DR:", LORA_AT_TIMEOUT_MS);
      return LORA_OK;
    }
    HAL_Delay(LORA_JOIN_RETRY_MS);
  }
  printf("[LoRa] JOIN echoue\r\n");
  return LORA_ERR_NOT_JOINED;
}

/* ----------------------------- Trame ------------------------------------ */
static void put_i16(uint8_t *p, float v, float scale, uint8_t ok)
{
  int32_t x = 0x7FFF;                              /* valeur invalide */
  if (ok != 0U)
  {
    float f = v * scale;
    x = (int32_t)(f + ((f >= 0.0f) ? 0.5f : -0.5f));
    if (x >  32766) { x =  32766; }
    if (x < -32768) { x = -32768; }
  }
  p[0] = (uint8_t)(((uint32_t)x >> 8) & 0xFFU);
  p[1] = (uint8_t)((uint32_t)x & 0xFFU);
}

static void put_u16(uint8_t *p, float v, float scale, uint8_t ok)
{
  int32_t x = 0xFFFF;                              /* valeur invalide */
  if (ok != 0U)
  {
    x = (int32_t)(v * scale + 0.5f);
    if (x < 0)      { x = 0; }
    if (x > 0xFFFE) { x = 0xFFFE; }
  }
  p[0] = (uint8_t)(((uint32_t)x >> 8) & 0xFFU);
  p[1] = (uint8_t)((uint32_t)x & 0xFFU);
}

void LoRa_PackSensors(const LoRa_SensorData_t *d, uint8_t out[LORA_PAYLOAD_SIZE])
{
  uint32_t i;

  put_i16(&out[0], d->temp_c,    100.0f, d->meteo_ok);
  put_u16(&out[2], d->hum_rh,    100.0f, d->meteo_ok);
  put_u16(&out[4], d->press_hpa,  10.0f, d->meteo_ok);
  for (i = 0U; i < 3U; i++)
  {
    put_i16(&out[6U  + 2U * i], d->acc_mg[i],   1.0f,   d->imu_ok);
    put_i16(&out[12U + 2U * i], d->gyr_mdps[i], 0.01f,  d->imu_ok);  /* mdps -> dps x10 */
    put_i16(&out[18U + 2U * i], d->acc2_mg[i],  1.0f,   d->acc2_ok);
  }
  put_u16(&out[24], d->dist_cm, 10.0f, d->dist_ok);
}

size_t LoRa_BytesToHex(const uint8_t *bytes, size_t len, char *out, size_t out_size)
{
  static const char hex[] = "0123456789ABCDEF";
  size_t i;

  if ((bytes == NULL) || (out == NULL) || (out_size < (2U * len + 1U))) { return 0U; }
  for (i = 0U; i < len; i++)
  {
    out[2U * i]      = hex[bytes[i] >> 4];
    out[2U * i + 1U] = hex[bytes[i] & 0x0FU];
  }
  out[2U * len] = '\0';
  return 2U * len;
}

LoRa_Status_t LoRa_SendSensors(const LoRa_SensorData_t *d)
{
  uint8_t payload[LORA_PAYLOAD_SIZE];
  char hex[2U * LORA_PAYLOAD_SIZE + 1U];
  char cmd[2U * LORA_PAYLOAD_SIZE + 20U];

  if (d == NULL) { return LORA_ERR_PARAM; }

  LoRa_PackSensors(d, payload);
  (void)LoRa_BytesToHex(payload, LORA_PAYLOAD_SIZE, hex, sizeof(hex));
  (void)snprintf(cmd, sizeof(cmd), "AT+MSGHEX=\"%s\"\r\n", hex);
  return LoRa_SendCmd(cmd, "+MSGHEX: Done", LORA_MSG_TIMEOUT_MS);
}

/* --------------------------- Envoi en TEXTE ----------------------------- */
#define LORA_TEXT_MAX   115U    /* taille max d'une trame en DR3 (SF9) EU868 */

LoRa_Status_t LoRa_SendText(const char *text)
{
  char cmd[LORA_TEXT_MAX + 16U];
  size_t len;

  if (text == NULL) { return LORA_ERR_PARAM; }
  len = strlen(text);
  if ((len == 0U) || (len > LORA_TEXT_MAX) || (strchr(text, '"') != NULL)) { return LORA_ERR_PARAM; }

  (void)snprintf(cmd, sizeof(cmd), "AT+MSG=\"%s\"\r\n", text);
  return LoRa_SendCmd(cmd, "+MSG: Done", LORA_MSG_TIMEOUT_MS);
}

static void fmt_val(char *out, size_t n, uint8_t ok, float v, const char *unit)
{
  if (ok != 0U) { (void)snprintf(out, n, "%.1f%s", v, unit); }
  else          { (void)snprintf(out, n, "erreur"); }
}

LoRa_Status_t LoRa_SendSensorsText(const LoRa_SensorData_t *d)
{
  static uint8_t part = 0U;          /* alterne Meteo / Mouvement a chaque envoi */
  char msg[LORA_TEXT_MAX + 1U];
  LoRa_Status_t st;

  if (d == NULL) { return LORA_ERR_PARAM; }

  if (part == 0U)
  {
    char t[16], h[16], p[16], di[16];
    fmt_val(t,  sizeof(t),  d->meteo_ok, d->temp_c,    "C");
    fmt_val(h,  sizeof(h),  d->meteo_ok, d->hum_rh,    "%");
    fmt_val(p,  sizeof(p),  d->meteo_ok, d->press_hpa, "hPa");
    fmt_val(di, sizeof(di), d->dist_ok,  d->dist_cm,   "cm");
    (void)snprintf(msg, sizeof(msg), "Meteo: Temp=%s Hum=%s Press=%s Dist=%s Feu=%s IA=%s",
                   t, h, p, di, d->flame ? "OUI" : "NON", d->ia_panic ? "PANIC" : "OK");
  }
  else
  {
    char a[40], g[40], a2[40];
    if (d->imu_ok)
    {
      (void)snprintf(a, sizeof(a), "%.0f,%.0f,%.0fmg", d->acc_mg[0], d->acc_mg[1], d->acc_mg[2]);
      (void)snprintf(g, sizeof(g), "%.1f,%.1f,%.1fdps",
                     d->gyr_mdps[0] / 1000.0f, d->gyr_mdps[1] / 1000.0f, d->gyr_mdps[2] / 1000.0f);
    }
    else
    {
      (void)snprintf(a, sizeof(a), "erreur");
      (void)snprintf(g, sizeof(g), "erreur");
    }
    if (d->acc2_ok) { (void)snprintf(a2, sizeof(a2), "%.0f,%.0f,%.0fmg", d->acc2_mg[0], d->acc2_mg[1], d->acc2_mg[2]); }
    else            { (void)snprintf(a2, sizeof(a2), "erreur"); }
    (void)snprintf(msg, sizeof(msg), "Mouvement: Acc=%s Gyro=%s Acc2=%s Feu=%s IA=%s",
                   a, g, a2, d->flame ? "OUI" : "NON", d->ia_panic ? "PANIC" : "OK");
  }

  st = LoRa_SendText(msg);
  if (st == LORA_OK) { part ^= 1U; }   /* on ne passe a l'autre message que si celui-ci est parti */
  return st;
}
