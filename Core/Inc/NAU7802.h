/*
 * NAU7802.h
 * -----------------------------------
 * Stepper Motor Driver Library
 * Copyright (c) 2028 PWB Design Service LLC. All rights reserved.
 *
 * This library is the property of PWB Design Service LLC and is provided
 * exclusively for use by PWB Design Service LLC. No other entity or individual
 * has the right to use, modify, or distribute this library without explicit
 * permission from PWB Design Service LLC.
 *
 * PWB Design Service LLC assumes no responsibility or liability for any
 * consequences resulting from the use of this library.
 *
 * Created on	: JUN 28, 2024
 *     Author	: Daniel Ismail
 *     Company	: PWB Design Service LLC
 *     Location	: Indiana, USA
 *     Property of PWB Design Service LLC
 */


#ifndef INC_NAU7802_H_
#define INC_NAU7802_H_


#include "main.h"
#include "stdio.h"


/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define NAU7802_ADDR 		0x2A 	///< I2C address
#define NAU7802_PU_CTRL		0x00 	///< Power control register
#define NAU7802_CTRL1		0x01 	///< Control/config register #1
#define NAU7802_CTRL2		0x02	///< Control/config register #2
#define NAU7802_ADC_B2		0x12	///< ADC output register (bits 23-16)
#define REG_ADC_OUT_B1      0x13    ///< ADC output register (bits 15-8)
#define REG_ADC_OUT_B0      0x14    ///< ADC output register (bits 7-0)

#define NAU7802_ADC 		0x15    ///< ADC / chopper control
#define NAU7802_PGA 		0x1B    ///< PGA control
#define NAU7802_POWER 		0x1C    ///< power control
#define NAU7802_REVISION_ID	0x1F   	///< Chip revision ID
#define VREF				3		///< Load Cell Voltage Reference


typedef enum _ldovoltages {
  NAU7802_4V5,
  NAU7802_4V2,
  NAU7802_3V9,
  NAU7802_3V6,
  NAU7802_3V3,
  NAU7802_3V0,
  NAU7802_2V7,
  NAU7802_2V4,
  NAU7802_EXTERNAL,
} NAU7802_LDOVoltage;

typedef enum _gains {
  NAU7802_GAIN_1,
  NAU7802_GAIN_2,
  NAU7802_GAIN_4,
  NAU7802_GAIN_8,
  NAU7802_GAIN_16,
  NAU7802_GAIN_32,
  NAU7802_GAIN_64,
  NAU7802_GAIN_128,
} NAU7802_Gain;

typedef enum _sample_rates {
  NAU7802_RATE_10SPS = 0,
  NAU7802_RATE_20SPS = 1,
  NAU7802_RATE_40SPS = 2,
  NAU7802_RATE_80SPS = 3,
  NAU7802_RATE_320SPS = 7,
} NAU7802_SampleRate;

typedef enum _calib_mode {
  NAU7802_CALMOD_INTERNAL = 0,
  NAU7802_CALMOD_OFFSET = 2,
  NAU7802_CALMOD_GAIN = 3,
} NAU7802_Calibration;


void NAU7802_Init(void);
void NAU7802_PerformInternalOffsetCalibration(void);
void NAU7802_Disable_Chopper(void);
long NAU7802_InitialOffsetFinder(void);
void Check_I2C_Error();
float Convert_ADC_to_Voltage(int32_t adc_value);
uint32_t NAU7802_Read_ADC(void);
int32_t updateRunningAverage(int32_t newValue);



#endif /* INC_NAU7802_H_ */
