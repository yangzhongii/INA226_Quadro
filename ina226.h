#ifndef INA226_H
#define INA226_H

#include "stm32f4xx_hal.h"  // STM32 HAL库
#include <stdint.h>

// INA226寄存器地址
#define INA226_REG_CONFIGURATION    0x00
#define INA226_REG_BUS_VOLTAGE      0x02
#define INA226_I2C_ADDR             0x40  // 默认地址0 (0x80 >> 1)

// 配置位掩码 (仅总线电压连续模式)
#define INA226_MODE_BUS_CONTINUOUS  0x05  // 仅总线电压连续
#define INA226_AVG_1                0x00  // 平均1次
#define INA226_VBUS_140US           0x00  // 总线电压转换时间140us

// 函数原型
HAL_StatusTypeDef ina226_init(I2C_HandleTypeDef *hi2c);
HAL_StatusTypeDef ina226_read_voltage(I2C_HandleTypeDef *hi2c, float *bus_voltage);  // V
void ina226_deinit(I2C_HandleTypeDef *hi2c);

#endif /* INA226_H */