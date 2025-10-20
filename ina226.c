#include "ina226.h"
#include <math.h>

// 常量
#define INA226_LSB_BUS_VOLTAGE  1.25e-3f  // 1.25mV/LSB

// 内部：写寄存器
static HAL_StatusTypeDef ina226_write_reg(I2C_HandleTypeDef *hi2c, uint8_t reg, uint16_t data) {
    uint8_t buf[3] = {reg, (data >> 8) & 0xFF, data & 0xFF};
    return HAL_I2C_Master_Transmit(hi2c, INA226_I2C_ADDR << 1, buf, 3, HAL_MAX_DELAY);
}

// 内部：读寄存器
static HAL_StatusTypeDef ina226_read_reg(I2C_HandleTypeDef *hi2c, uint8_t reg, uint16_t *data) {
    HAL_StatusTypeDef status = HAL_I2C_Master_Transmit(hi2c, INA226_I2C_ADDR << 1, &reg, 1, HAL_MAX_DELAY);
    if (status != HAL_OK) return status;
    return HAL_I2C_Master_Receive(hi2c, INA226_I2C_ADDR << 1, (uint8_t*)data, 2, HAL_MAX_DELAY);
}

// 初始化
HAL_StatusTypeDef ina226_init(I2C_HandleTypeDef *hi2c) {
    uint16_t config = (INA226_AVG_1 << 9) | (0 << 6) | (INA226_VBUS_140US << 3) | INA226_MODE_BUS_CONTINUOUS;
    if (ina226_write_reg(hi2c, INA226_REG_CONFIGURATION, config) != HAL_OK) {
        return HAL_ERROR;
    }
    return HAL_OK;
}

// 读取总线电压 (V)
HAL_StatusTypeDef ina226_read_voltage(I2C_HandleTypeDef *hi2c, float *bus_voltage) {
    uint16_t raw_bus;
    if (ina226_read_reg(hi2c, INA226_REG_BUS_VOLTAGE, &raw_bus) != HAL_OK) {
        return HAL_ERROR;
    }
    *bus_voltage = (raw_bus >> 3) * INA226_LSB_BUS_VOLTAGE;  // V
    return HAL_OK;
}

// 去初始化
void ina226_deinit(I2C_HandleTypeDef *hi2c) {
    uint16_t config = 0x0000;  // 关机
    ina226_write_reg(hi2c, INA226_REG_CONFIGURATION, config);
}