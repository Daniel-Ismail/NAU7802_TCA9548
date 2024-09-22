/*
 * TCA9548.c
 *
 *  Created on: Jul 6, 2024
 *      Author: daniel
 */

#include "TCA9548.h"
#include "stm32f446xx.h"


extern I2C_HandleTypeDef hi2c1;
extern void Check_I2C_Error();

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

        HAL_Delay(100);

        // De-initialize the I2C peripheral
        HAL_I2C_DeInit(&hi2c1);
        printf("I2C DeINIT\n");

        HAL_Delay(1000);

        //Most Important Part

        GPIO_InitTypeDef GPIO_InitStruct = {0};

            // Configure SCL (GPIOB Pin 8) as output
            GPIO_InitStruct.Pin = GPIO_PIN_8;
            GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
            GPIO_InitStruct.Pull = GPIO_NOPULL;
            GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
            HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

            // Configure SDA (GPIOB Pin 9) as output
            GPIO_InitStruct.Pin = GPIO_PIN_9;
            HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);



        // Bus recovery: Generate 9 clock pulses on SCL and check SDA
        for (int i = 0; i < 9; i++) {
            HAL_GPIO_WritePin(GPIOB, GPIO_PIN_8, GPIO_PIN_SET);  // Set SCL high
            HAL_Delay(1);                                        // Small delay

            if (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_9) == GPIO_PIN_SET) {  // If SDA is high, stop toggling
                break;
            }

            HAL_GPIO_WritePin(GPIOB, GPIO_PIN_8, GPIO_PIN_RESET); // Set SCL low
            HAL_Delay(1);                                        // Small delay
            printf("SCL Toggle: %d\n", i);
        }

        // After toggling SCL, try to send a STOP condition
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_9, GPIO_PIN_RESET);  // Set SDA low
        HAL_Delay(1);
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_8, GPIO_PIN_SET);    // Set SCL high
        HAL_Delay(1);
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_9, GPIO_PIN_SET);    // Set SDA high (STOP condition)
        HAL_Delay(1);


        HAL_Delay(1000);

        // Re-initialize the I2C peripheral
        HAL_I2C_Init(&hi2c1);
        printf("I2C init\n");

    }
}

// Function to check for I2C error




