/*
 * TCA9548.h
 *
 *  Created on: Jul 6, 2024
 *      Author: daniel
 */

#ifndef INC_TCA9548_H_
#define INC_TCA9548_H_

#include "stm32f4xx_hal.h"
#include <stdint.h>
#include <stdio.h>

// Define the I2C address for the TCA9548 multiplexer
#define TCA9548_ADDR 0x70

// Function to set the TCA9548 channel
void TCA9548_SetChannel(I2C_HandleTypeDef *hi2c, uint8_t channel);


#endif /* INC_TCA9548_H_ */
