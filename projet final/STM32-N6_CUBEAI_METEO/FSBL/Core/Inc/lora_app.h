/**
  ******************************************************************************
  * @file    lora_app.h
  * @brief   Envoi de TOUTES les mesures vers The Things Network via un module
  *          Seeed LoRa-E5 (commandes AT sur UART, 9600 bauds, "\r\n").
  *
  *  Trame montante : 26 octets, big-endian (voir decodeur TTN)
  *   octets  0-1  temperature   int16   C   x100
  *   octets  2-3  humidite      uint16  %RH x100
  *   octets  4-5  pression      uint16  hPa x10
  *   octets  6-11 acc  X,Y,Z    int16   mg          (LSM6DSV16X)
  *   octets 12-17 gyro X,Y,Z    int16   dps x10     (LSM6DSV16X)
  *   octets 18-23 acc2 X,Y,Z    int16   mg          (LSM6DSO16IS)
  *   octets 24-25 distance      uint16  cm  x10     (HC-SR04)
  *   Valeur invalide (capteur en erreur) : 0x7FFF (int16) ou 0xFFFF (uint16)
  ******************************************************************************
  */
#ifndef LORA_APP_H
#define LORA_APP_H

#include "main.h"
#include <stdint.h>
#include <stddef.h>

#define LORA_PAYLOAD_SIZE   26U

/* Toutes les mesures a envoyer (unites physiques) + validite de chaque groupe */
typedef struct
{
  float   temp_c, hum_rh, press_hpa;  uint8_t meteo_ok;
  float   acc_mg[3], gyr_mdps[3];     uint8_t imu_ok;
  float   acc2_mg[3];                 uint8_t acc2_ok;
  float   dist_cm;                    uint8_t dist_ok;
  uint8_t flame;                      /* 1 = flamme detectee (capteur D11) */
  uint8_t ia_panic;                   /* 1 = le modele IA Soy Luna predit PANIC */
} LoRa_SensorData_t;

typedef enum
{
  LORA_OK = 0,
  LORA_ERR_UART,        /* erreur HAL UART / reponse ERROR        */
  LORA_ERR_TIMEOUT,     /* pas de reponse attendue dans le delai  */
  LORA_ERR_NOT_JOINED,  /* module pas joint au reseau             */
  LORA_ERR_BUSY,        /* duty-cycle / pas de canal libre        */
  LORA_ERR_PARAM
} LoRa_Status_t;

LoRa_Status_t LoRa_Init(UART_HandleTypeDef *huart);   /* teste "AT"             */
LoRa_Status_t LoRa_Join(uint32_t max_tries);          /* OTAA + debit fixe DR3  */

/* Empaquette les mesures en LORA_PAYLOAD_SIZE octets big-endian */
void   LoRa_PackSensors(const LoRa_SensorData_t *d, uint8_t out[LORA_PAYLOAD_SIZE]);
/* Octets -> chaine hexadecimale majuscule ('\0' final). out_size >= 2*len+1 */
size_t LoRa_BytesToHex(const uint8_t *bytes, size_t len, char *out, size_t out_size);
/* Empaquette + AT+MSGHEX="..." + attente "+MSGHEX: Done" */
LoRa_Status_t LoRa_SendSensors(const LoRa_SensorData_t *d);

/* Envoi en TEXTE lisible (AT+MSG="..."), 115 caracteres max, sans guillemet */
LoRa_Status_t LoRa_SendText(const char *text);
/* Envoie les mesures en texte, en alternant 2 messages :
   "Meteo: Temp=19.9C Hum=49.5% Press=1006.8hPa Dist=44.9cm"
   "Mouvement: Acc=19,153,988mg Gyro=-0.2,0.2,0.1dps Acc2=148,-24,986mg" */
LoRa_Status_t LoRa_SendSensorsText(const LoRa_SensorData_t *d);

LoRa_Status_t LoRa_SendCmd(const char *cmd, const char *expect, uint32_t timeout_ms);

#endif /* LORA_APP_H */
