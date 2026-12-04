/**
  ******************************************************************************
  * @file    iks4a1_sensors.c
  * @brief   Pilotes minimaux (registre, HAL I2C, polling) pour X-NUCLEO-IKS4A1
  ******************************************************************************
  */
#include "iks4a1_sensors.h"
#include <stddef.h>

#define I2C_TIMEOUT_MS        100U

/* ============================ LSM6DSV16X ================================= */
#define LSM6DSV16X_ADDR       (0x6BU << 1)   /* SA0 = 1 sur IKS4A1          */
#define LSM6DSV16X_WHO_AM_I   0x0FU          /* valeur attendue 0x70        */
#define LSM6DSV16X_ID         0x70U
#define LSM6DSV16X_CTRL1      0x10U          /* OP_MODE_XL[6:4] ODR_XL[3:0] */
#define LSM6DSV16X_CTRL2      0x11U          /* OP_MODE_G[6:4]  ODR_G[3:0]  */
#define LSM6DSV16X_CTRL3      0x12U          /* BOOT|BDU|..|IF_INC|..|SW_RESET */
#define LSM6DSV16X_CTRL6      0x15U          /* FS_G[3:0]                   */
#define LSM6DSV16X_CTRL8      0x17U          /* FS_XL[1:0]                  */
#define LSM6DSV16X_STATUS     0x1EU          /* TDA|GDA|XLDA                */
#define LSM6DSV16X_OUT_TEMP_L 0x20U          /* TEMP(2) + G(6) + XL(6)      */

#define LSM6DSV16X_ODR_120HZ  0x06U          /* mode haute performance      */
#define LSM6DSV16X_FS_XL_2G   0x00U
#define LSM6DSV16X_FS_G_2000  0x04U
#define LSM6DSV16X_XL_MG_LSB    0.061f       /* +/-2 g    : 0.061 mg/LSB    */
#define LSM6DSV16X_GY_MDPS_LSB  70.0f        /* +/-2000 dps : 70 mdps/LSB   */

/* ============================== LPS22DF ================================== */
#define LPS22DF_ADDR          (0x5DU << 1)
#define LPS22DF_WHO_AM_I      0x0FU
#define LPS22DF_ID            0xB4U
#define LPS22DF_CTRL_REG1     0x10U          /* ODR[6:3] AVG[2:0]           */
#define LPS22DF_CTRL_REG2     0x11U          /* BOOT|..|EN_LPFP|BDU|SWRESET|..|ONESHOT */
#define LPS22DF_STATUS        0x27U          /* T_DA bit1, P_DA bit0        */
#define LPS22DF_PRESS_OUT_XL  0x28U          /* P(3) + T(2)                 */

/* =============================== SHT40 =================================== */
#define SHT40_ADDR            (0x44U << 1)
#define SHT40_CMD_MEAS_HIGH   0xFDU          /* mesure haute precision      */
#define SHT40_CMD_SOFT_RESET  0x94U

static I2C_HandleTypeDef *s_hi2c = NULL;

/* --------------------------- acces bus ----------------------------------- */
static int32_t reg_read(uint16_t dev, uint8_t reg, uint8_t *buf, uint16_t len)
{
  return (HAL_I2C_Mem_Read(s_hi2c, dev, reg, I2C_MEMADD_SIZE_8BIT, buf, len,
                           I2C_TIMEOUT_MS) == HAL_OK) ? 0 : -1;
}

static int32_t reg_write(uint16_t dev, uint8_t reg, uint8_t val)
{
  return (HAL_I2C_Mem_Write(s_hi2c, dev, reg, I2C_MEMADD_SIZE_8BIT, &val, 1U,
                            I2C_TIMEOUT_MS) == HAL_OK) ? 0 : -1;
}

/* Attend qu'un bit (auto-efface) repasse a 0 */
static int32_t wait_bit_clear(uint16_t dev, uint8_t reg, uint8_t mask, uint32_t timeout_ms)
{
  uint8_t v = mask;
  uint32_t t0 = HAL_GetTick();
  do
  {
    if (reg_read(dev, reg, &v, 1U) != 0) { return -1; }
    if ((v & mask) == 0U) { return 0; }
  } while ((HAL_GetTick() - t0) < timeout_ms);
  return -3;
}

/* Attend que tous les bits de 'mask' soient a 1 */
static int32_t wait_bits_set(uint16_t dev, uint8_t reg, uint8_t mask, uint32_t timeout_ms)
{
  uint8_t v = 0U;
  uint32_t t0 = HAL_GetTick();
  do
  {
    if (reg_read(dev, reg, &v, 1U) != 0) { return -1; }
    if ((v & mask) == mask) { return 0; }
  } while ((HAL_GetTick() - t0) < timeout_ms);
  return -3;
}

/* ============================ LSM6DSV16X ================================= */
int32_t LSM6DSV16X_Init(I2C_HandleTypeDef *hi2c)
{
  uint8_t v = 0U;
  int32_t ret;

  s_hi2c = hi2c;

  if (reg_read(LSM6DSV16X_ADDR, LSM6DSV16X_WHO_AM_I, &v, 1U) != 0) { return -1; }
  if (v != LSM6DSV16X_ID) { return -2; }

  /* Software reset puis attente fin de reset */
  if (reg_write(LSM6DSV16X_ADDR, LSM6DSV16X_CTRL3, 0x01U) != 0) { return -1; }
  ret = wait_bit_clear(LSM6DSV16X_ADDR, LSM6DSV16X_CTRL3, 0x01U, 50U);
  if (ret != 0) { return ret; }

  /* BDU = 1 (bit6), IF_INC = 1 (bit2) */
  if (reg_write(LSM6DSV16X_ADDR, LSM6DSV16X_CTRL3, 0x44U) != 0) { return -1; }

  /* Pleine echelle accelerometre : +/-2 g */
  if (reg_read(LSM6DSV16X_ADDR, LSM6DSV16X_CTRL8, &v, 1U) != 0) { return -1; }
  v = (uint8_t)((v & ~0x03U) | LSM6DSV16X_FS_XL_2G);
  if (reg_write(LSM6DSV16X_ADDR, LSM6DSV16X_CTRL8, v) != 0) { return -1; }

  /* Pleine echelle gyroscope : +/-2000 dps */
  if (reg_read(LSM6DSV16X_ADDR, LSM6DSV16X_CTRL6, &v, 1U) != 0) { return -1; }
  v = (uint8_t)((v & ~0x0FU) | LSM6DSV16X_FS_G_2000);
  if (reg_write(LSM6DSV16X_ADDR, LSM6DSV16X_CTRL6, v) != 0) { return -1; }

  /* ODR en dernier : demarre les mesures (120 Hz, haute performance) */
  if (reg_write(LSM6DSV16X_ADDR, LSM6DSV16X_CTRL1, LSM6DSV16X_ODR_120HZ) != 0) { return -1; }
  if (reg_write(LSM6DSV16X_ADDR, LSM6DSV16X_CTRL2, LSM6DSV16X_ODR_120HZ) != 0) { return -1; }

  return 0;
}

int32_t LSM6DSV16X_Read(IKS4A1_Imu_t *d)
{
  uint8_t b[14];
  int32_t ret;
  uint32_t i;

  if ((d == NULL) || (s_hi2c == NULL)) { return -1; }

  /* Polling : XLDA (bit0) et GDA (bit1) */
  ret = wait_bits_set(LSM6DSV16X_ADDR, LSM6DSV16X_STATUS, 0x03U, 100U);
  if (ret != 0) { return ret; }

  /* Lecture en rafale : OUT_TEMP_L .. OUTZ_H_A (14 octets) */
  if (reg_read(LSM6DSV16X_ADDR, LSM6DSV16X_OUT_TEMP_L, b, 14U) != 0) { return -1; }

  d->temp_c = ((float)(int16_t)((uint16_t)b[1] << 8 | b[0]) / 256.0f) + 25.0f;
  for (i = 0U; i < 3U; i++)
  {
    d->raw_gy[i] = (int16_t)((uint16_t)b[3U + 2U * i] << 8 | b[2U + 2U * i]);
    d->raw_xl[i] = (int16_t)((uint16_t)b[9U + 2U * i] << 8 | b[8U + 2U * i]);
    d->acc_mg[i]   = (float)d->raw_xl[i] * LSM6DSV16X_XL_MG_LSB;
    d->gyr_mdps[i] = (float)d->raw_gy[i] * LSM6DSV16X_GY_MDPS_LSB;
  }
  return 0;
}

/* ============================ LSM6DSO16IS ================================ */
/* Repris du projet LunarBrain2 : CTRL3_C=0x44, CTRL1_XL=0x40, lecture 0x28 */
#define LSM6DSO16IS_ADDR      (0x6AU << 1)   /* SA0 = 0 sur IKS4A1          */
#define LSM6DSO16IS_ID        0x22U          /* WHO_AM_I (0x0F)             */
#define LSM6DSO16IS_CTRL1_XL  0x10U          /* ODR_XL[7:4] FS_XL[3:2]      */
#define LSM6DSO16IS_CTRL3_C   0x12U          /* BDU bit6, IF_INC bit2       */
#define LSM6DSO16IS_STATUS    0x1EU          /* XLDA bit0                   */
#define LSM6DSO16IS_OUTX_L_A  0x28U

int32_t LSM6DSO16IS_Init(I2C_HandleTypeDef *hi2c)
{
  uint8_t v = 0U;

  s_hi2c = hi2c;

  if (reg_read(LSM6DSO16IS_ADDR, 0x0FU, &v, 1U) != 0) { return -1; }
  if (v != LSM6DSO16IS_ID) { return -2; }

  if (reg_write(LSM6DSO16IS_ADDR, LSM6DSO16IS_CTRL3_C, 0x44U) != 0) { return -1; }  /* BDU + IF_INC   */
  if (reg_write(LSM6DSO16IS_ADDR, LSM6DSO16IS_CTRL1_XL, 0x40U) != 0) { return -1; } /* 104 Hz, +/-2 g */
  HAL_Delay(100U);
  return 0;
}

int32_t LSM6DSO16IS_ReadAcc(int16_t raw[3], float acc_mg[3])
{
  uint8_t b[6];
  int32_t ret;
  uint32_t i;

  if ((raw == NULL) || (acc_mg == NULL) || (s_hi2c == NULL)) { return -1; }

  ret = wait_bits_set(LSM6DSO16IS_ADDR, LSM6DSO16IS_STATUS, 0x01U, 100U);   /* XLDA */
  if (ret != 0) { return ret; }

  if (reg_read(LSM6DSO16IS_ADDR, LSM6DSO16IS_OUTX_L_A, b, 6U) != 0) { return -1; }

  for (i = 0U; i < 3U; i++)
  {
    raw[i]    = (int16_t)((uint16_t)b[2U * i + 1U] << 8 | b[2U * i]);
    acc_mg[i] = (float)raw[i] * 0.061f;                                     /* +/-2 g */
  }
  return 0;
}

/* ============================== LPS22DF ================================== */
int32_t LPS22DF_Init(I2C_HandleTypeDef *hi2c)
{
  uint8_t v = 0U;
  int32_t ret;

  s_hi2c = hi2c;

  if (reg_read(LPS22DF_ADDR, LPS22DF_WHO_AM_I, &v, 1U) != 0) { return -1; }
  if (v != LPS22DF_ID) { return -2; }

  /* SWRESET (bit2) */
  if (reg_write(LPS22DF_ADDR, LPS22DF_CTRL_REG2, 0x04U) != 0) { return -1; }
  ret = wait_bit_clear(LPS22DF_ADDR, LPS22DF_CTRL_REG2, 0x04U, 50U);
  if (ret != 0) { return ret; }

  /* BDU = 1 (bit3) */
  if (reg_write(LPS22DF_ADDR, LPS22DF_CTRL_REG2, 0x08U) != 0) { return -1; }

  /* ODR = 25 Hz (0100), AVG = 16 (010) */
  if (reg_write(LPS22DF_ADDR, LPS22DF_CTRL_REG1, (uint8_t)((0x04U << 3) | 0x02U)) != 0) { return -1; }

  return 0;
}

int32_t LPS22DF_Read(float *press_hpa, float *temp_c)
{
  uint8_t b[5];
  int32_t raw_p;
  int32_t ret;

  if ((press_hpa == NULL) || (temp_c == NULL) || (s_hi2c == NULL)) { return -1; }

  /* Polling : P_DA (bit0) et T_DA (bit1) */
  ret = wait_bits_set(LPS22DF_ADDR, LPS22DF_STATUS, 0x03U, 200U);
  if (ret != 0) { return ret; }

  if (reg_read(LPS22DF_ADDR, LPS22DF_PRESS_OUT_XL, b, 5U) != 0) { return -1; }

  raw_p = (int32_t)((uint32_t)b[2] << 24 | (uint32_t)b[1] << 16 | (uint32_t)b[0] << 8) >> 8;
  *press_hpa = (float)raw_p / 4096.0f;
  *temp_c    = (float)(int16_t)((uint16_t)b[4] << 8 | b[3]) / 100.0f;
  return 0;
}

/* =============================== SHT40 =================================== */
static uint8_t sht40_crc8(const uint8_t *data)
{
  uint8_t crc = 0xFFU;
  uint32_t i, bit;
  for (i = 0U; i < 2U; i++)
  {
    crc ^= data[i];
    for (bit = 0U; bit < 8U; bit++)
    {
      crc = (crc & 0x80U) ? (uint8_t)((crc << 1) ^ 0x31U) : (uint8_t)(crc << 1);
    }
  }
  return crc;
}

int32_t SHT40_Init(I2C_HandleTypeDef *hi2c)
{
  uint8_t cmd = SHT40_CMD_SOFT_RESET;

  s_hi2c = hi2c;
  if (HAL_I2C_Master_Transmit(s_hi2c, SHT40_ADDR, &cmd, 1U, I2C_TIMEOUT_MS) != HAL_OK) { return -1; }
  HAL_Delay(2U);
  return 0;
}

int32_t SHT40_Read(float *temp_c, float *hum_rh)
{
  uint8_t cmd = SHT40_CMD_MEAS_HIGH;
  uint8_t b[6];
  uint16_t st, srh;
  float rh;

  if ((temp_c == NULL) || (hum_rh == NULL) || (s_hi2c == NULL)) { return -1; }

  if (HAL_I2C_Master_Transmit(s_hi2c, SHT40_ADDR, &cmd, 1U, I2C_TIMEOUT_MS) != HAL_OK) { return -1; }
  HAL_Delay(10U);   /* duree de mesure haute precision : 8.3 ms max */
  if (HAL_I2C_Master_Receive(s_hi2c, SHT40_ADDR, b, 6U, I2C_TIMEOUT_MS) != HAL_OK) { return -1; }

  if ((sht40_crc8(&b[0]) != b[2]) || (sht40_crc8(&b[3]) != b[5])) { return -4; }

  st  = (uint16_t)((uint16_t)b[0] << 8 | b[1]);
  srh = (uint16_t)((uint16_t)b[3] << 8 | b[4]);

  *temp_c = -45.0f + (175.0f * (float)st / 65535.0f);
  rh      = -6.0f + (125.0f * (float)srh / 65535.0f);
  if (rh < 0.0f)   { rh = 0.0f; }
  if (rh > 100.0f) { rh = 100.0f; }
  *hum_rh = rh;
  return 0;
}
