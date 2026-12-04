/**
  ******************************************************************************
  * @file    iks4a1_sensors.h
  * @brief   Acces registre (HAL I2C, polling) aux capteurs de la X-NUCLEO-IKS4A1
  *          - LSM6DSV16X @0x6B : accelerometre + gyroscope (mg / mdps)
  *          - LPS22DF    @0x5D : pression (hPa)
  *          - SHT40      @0x44 : temperature (degC) + humidite (%RH)
  ******************************************************************************
  */
#ifndef IKS4A1_SENSORS_H
#define IKS4A1_SENSORS_H

#include "main.h"
#include <stdint.h>

typedef struct
{
  int16_t raw_xl[3];     /* accelerometre brut X,Y,Z (LSB) */
  int16_t raw_gy[3];     /* gyroscope brut X,Y,Z (LSB)     */
  float   acc_mg[3];     /* acceleration en mg             */
  float   gyr_mdps[3];   /* vitesse angulaire en mdps      */
  float   temp_c;        /* temperature interne IMU (degC) */
} IKS4A1_Imu_t;

/* Codes retour : 0 OK, -1 bus I2C, -2 WHO_AM_I incorrect, -3 timeout, -4 CRC */
int32_t LSM6DSV16X_Init(I2C_HandleTypeDef *hi2c);
int32_t LSM6DSV16X_Read(IKS4A1_Imu_t *d);

/* LSM6DSO16IS @0x6A : accelerometre (meme config que le projet LunarBrain2) */
int32_t LSM6DSO16IS_Init(I2C_HandleTypeDef *hi2c);
int32_t LSM6DSO16IS_ReadAcc(int16_t raw[3], float acc_mg[3]);

int32_t LPS22DF_Init(I2C_HandleTypeDef *hi2c);
int32_t LPS22DF_Read(float *press_hpa, float *temp_c);

int32_t SHT40_Init(I2C_HandleTypeDef *hi2c);
int32_t SHT40_Read(float *temp_c, float *hum_rh);

#endif /* IKS4A1_SENSORS_H */
