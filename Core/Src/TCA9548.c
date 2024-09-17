/*
 * TCA9548.c
 *
 *  Created on: Jul 6, 2024
 *      Author: daniel
 */

#include "TCA9548.h"

// Function to set the TCA9548 channel
void TCA9548_SetChannel(I2C_HandleTypeDef *hi2c, uint8_t channel) {
    if (channel > 7) {
        return; // Channel out of range, do nothing
    }

    uint8_t command = 1 << channel;
    HAL_StatusTypeDef status = HAL_I2C_Master_Transmit(hi2c, (TCA9548_ADDR << 1), &command, 1, 1000);

    if (status != HAL_OK) {
        // Handle transmission error
        printf("I2C Transmission Error HAL WRITE MUX: %d\n", status);
    }
}


