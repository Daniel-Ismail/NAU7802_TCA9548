/*
 * NAU7802.c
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


#include "nau7802.h"
#include "stm32f446xx.h"

static uint8_t pu_ctrl_value;
static uint8_t ctrl1_value;
static uint8_t ctrl2_value;
static uint8_t pga_value;
static uint8_t sampleCount = 0;
static uint8_t averageAmount = 50;

float	count = 0;
long	val = 0;

static int32_t runningTotal = 0;


extern I2C_HandleTypeDef hi2c1;
extern void Check_I2C_Error();


// Function to write to a register
HAL_StatusTypeDef WriteRegister(uint8_t reg, uint8_t value)
{
    HAL_StatusTypeDef status = HAL_I2C_Mem_Write(&hi2c1, (NAU7802_ADDR << 1), reg, I2C_MEMADD_SIZE_8BIT, &value, 1, 1000);
    if (status != HAL_OK) {
        printf("I2C Write Error HAL WRITE NAU: %d\n", status);
        Check_I2C_Error();
    }
    HAL_Delay(10);
    return status;
}

// Function to read from a register
HAL_StatusTypeDef ReadRegister(uint8_t reg, uint8_t *value)
{
    HAL_StatusTypeDef status = HAL_I2C_Mem_Read(&hi2c1, (NAU7802_ADDR << 1), reg, I2C_MEMADD_SIZE_8BIT, value, 1, 1000);
    if (status != HAL_OK) {
        printf("I2C Read Error HAL READ NAU : %d\n", status);
        Check_I2C_Error();
    }
    HAL_Delay(10);
    return status;
}



/*
 * REG0x00: PU_CTRL
 * Register Default = 0x00
 *
 * Bit  Name        Description
 * 7    AVVDS       AVDD source select
 *                  1 = Internal LDO
 *                  0 = AVDD pin input (default)
 *
 * 6    OSCS        System clock source select
 *                  1 = External Crystal
 *                  0 = Internal RC oscillator (default)
 *
 * 5    CR          Cycle ready (Read Only Status)
 *                  1 = ADC DATA is ready
 *
 * 4    CS          Cycle start
 *                  Synchronize conversion to the rising edge of this register
 *
 * 3    PUR         Power up ready (Read Only Status)
 *                  1 = Power Up ready
 *                  0 = Power down, not ready
 *
 * 2    PUA         Power up analog circuit
 *                  1 = Power up the chip analog circuits (PUD must be 1)
 *                  0 = Power down (default)
 *
 * 1    PUD         Power up digital circuit
 *                  1 = Power up the chip digital logic
 *                  0 = Power down (default)
 *
 * 0    RR          Register reset
 *                  1 = Register Reset, reset all register except RR
 *                  0 = Normal Operation (default)
 *                  RR is a level trigger reset control. RR=1, enter reset state,
 *                  RR=0, leave reset state back to normal state.
 */



/*
 * REG0x01: CTRL1
 * Register Default = 0x00
 *
 * Bit  Name        Description
 * 7    CRP         Conversion Ready Pin Polarity (16 Pin Package Only)
 *                  1 = CRDY pin is LOW Active (Ready when 0)
 *                  0 = CRDY pin is High Active (Ready when 1) (default)
 *
 * 6    DRDY_SEL    Select the function of DRDY pin
 *                  1: DRDY output the Buffered Crystal Clock if OSCS=1
 *                     output the internal OSC clock if OSCS=0
 *                  0: DRDY output the conversion ready (default)
 *
 * 5:3  VLDO        LDO Voltage
 *                  111 = 2.4
 *                  110 = 2.7
 *                  101 = 3.0
 *                  100 = 3.3
 *                  011 = 3.6
 *                  010 = 3.9
 *                  001 = 4.2
 *                  000 = 4.5 (default)
 *
 * 2:0  GAINS       Gain select
 *                  111 = x128
 *                  110 = x64
 *                  101 = x32
 *                  100 = x16
 *                  011 = x8
 *                  010 = x4
 *                  001 = x2
 *                  000 = x1 (default)
 */

/*
   * REG0x02: CTRL2
   * Register Default = 0x00
   *
   * Bit  Name        Description
   * 7    CHS         Analog input channel select
   *                  1 = Ch2
   *                  0 = Ch1 (default)
   *
   * 6:4  CRS         Conversion rate select
   *                  111 = 320SPS
   *                  011 = 80SPS
   *                  010 = 40SPS
   *                  001 = 20SPS
   *                  000 = 10SPS (default)
   *
   * 3    CAL_ERR     Read Only calibration result
   *                  1: there is error in this calibration
   *                  0: there is no error
   *
   * 2    CALS        Write 1 to this bit will trigger calibration based on the
   *                  selection in CALMOD[1:0]
   *                  This is an "Action" register bit. When calibration is
   *                  finished, it will reset to 0
   *                  While this bit is still 1, the chip is still calibrating. An
   *                  I2C write to this bit will be ignored and no additional
   *                  calibration will be triggered
   *
   * 1:0  CALMOD      11 = Gain Calibration System
   *                  10 = Offset Calibration System
   *                  01 = Reserved
   *                  00 = Offset Calibration Internal (default)
   */


void NAU7802_Init(void) {

	// READ register values
	ReadRegister(NAU7802_PU_CTRL, &pu_ctrl_value);
	ReadRegister(NAU7802_CTRL1, &ctrl1_value);
	ReadRegister(NAU7802_CTRL2, &ctrl2_value);
	ReadRegister(NAU7802_PGA, &pga_value);

	// Reset all register values
	WriteRegister(NAU7802_PU_CTRL, 0x01); 				//0b00000001 or 0x01 - Set RR bit to 1
	HAL_Delay(10); 										// Delay to ensure reset is processed
	WriteRegister(NAU7802_PU_CTRL, 0x00); 				//0b00000000 or 0x00 - Clear RR bit

	// Enter normal operation

	WriteRegister(NAU7802_PU_CTRL, 0x02);				//0b00000010 or 0x02 - Enter normal operation, PUD to 1
	WriteRegister(NAU7802_CTRL1, (NAU7802_3V0 << 3)); 	//0b00101010 or 0x2A - Set LDO to 3V

	//AVDD source as internal LDO
	ReadRegister(NAU7802_PU_CTRL, &pu_ctrl_value);		//MUST READ NAU7802_PU_CTRL
    pu_ctrl_value |= 1<<7; 								// Set bit 7 to 1
    WriteRegister(NAU7802_PU_CTRL, pu_ctrl_value);		//0b10101010 or 0xAA - AVDD source as internal LDO

    //Power up analog circuitry
    pu_ctrl_value |= 1<<2; 								// Set bit 2 to 1
    WriteRegister(NAU7802_PU_CTRL, pu_ctrl_value);		//0b10101110 or 0xAE - PUA to 1

    //Ensuring AIN is set to Channel 1
    ctrl2_value &= ~0x01; 								// Clear bit 1
    WriteRegister(NAU7802_CTRL2, ctrl2_value);			// Clear CHS bit to select channel 1

    //Set Gain to 128
    ctrl1_value |= NAU7802_GAIN_128;					// CTRL VALUE |= [ DEC 7 / 0111 ]
    WriteRegister(NAU7802_CTRL1, ctrl1_value);			//0x1 = 0b00101000 -> 0b00101111 / 0x2F

    // Set sample rate to 10SPS
    WriteRegister(NAU7802_CTRL2, NAU7802_RATE_10SPS << 4);

    // Ensure RD_OTP_SEL is 0 (default state)
    pga_value &=~(1<<7); 								// Ensure RD_OTP_SEL is 0
    WriteRegister(NAU7802_PGA, pga_value);

}

uint32_t NAU7802_Read_ADC(void) {

    uint8_t adc_data[3];

    //Write to REG0x15 to update ADC registers
    if (WriteRegister(NAU7802_ADC, 0x30) != HAL_OK) {
        printf("I2C:NAU7802:ADC Update Error\n");
        return 0;
    }

    // Ensure RD_OTP_SEL is 0 (default state) before reading ADC registers
    uint8_t pga_value;
    if (ReadRegister(NAU7802_PGA, &pga_value) != HAL_OK) {
        printf("I2C:NAU7802:Unable to ensure RD_OTP_SEL is 0\n");
        return 0;
    }

    pga_value &= ~(1 << 7); // Ensure RD_OTP_SEL is 0
    if (WriteRegister(NAU7802_PGA, pga_value) != HAL_OK) {
        printf("I2C:NAU7802:Write Error: Unable to set RD_OTP_SEL to 0\n");
        return 0;
     }
    // Read ADC output registers (burst read)
    if (HAL_I2C_Mem_Read(&hi2c1, NAU7802_ADDR << 1, NAU7802_ADC_B2, I2C_MEMADD_SIZE_8BIT, adc_data, 3, 1000) != HAL_OK) {
        printf("I2C:NAU7802:ADC Read Error\n");
        return 0;
    }

    // Combine the 3 bytes into a 24-bit value
    uint32_t adc_value = (adc_data[0] << 16) | (adc_data[1] << 8) | adc_data[2];

    // Sign extend if necessary
    if (adc_value & 0x00800000) {
        adc_value |= 0xFF000000;
    }

    return adc_value;
}


void NAU7802_Disable_Chopper(void){
	WriteRegister(NAU7802_ADC, 0x30);

	pga_value |= 1<<0; //Chopper disabled
	pga_value |= 1<<5; //PGA output buffer enable
	pga_value &=~(1<<6); //improved accuracy and higher DC gain, with ESR < 1ohm

	WriteRegister(NAU7802_PGA,pga_value);
}


// Function to update running average
int32_t updateRunningAverage(int32_t newValue) {
    runningTotal += newValue;
    sampleCount++;

    if (sampleCount >= averageAmount) {
        int32_t average = runningTotal / averageAmount;
        // Reset running total and sample count
        runningTotal = 0;
        sampleCount = 0;
        return average;
    } else {
        return runningTotal / sampleCount; // Return the current average
    }
}

float Convert_ADC_to_Voltage(int32_t adc_value) {
    // Assuming a reference voltage of VREF and a 24-bit ADC
    float voltage = ((float)adc_value / (1 << 23)) * VREF;
    return voltage;
}



void NAU7802_PerformInternalOffsetCalibration(){

	ReadRegister(NAU7802_CTRL2, &ctrl2_value);

    // Set CALMOD to 00 (Internal Offset Calibration)
    ctrl2_value &= ~(0x03); // Clear CALMOD bits
    ctrl2_value |= (0x00);  // Set CALMOD to 00

    // Write back to CTRL2 register
    WriteRegister(NAU7802_CTRL2, ctrl2_value);

    // Trigger calibration by setting CALS bit (bit 2)
    ctrl2_value |= (1 << 2); // Set CALS bit

    // Write back to CTRL2 register
    WriteRegister(NAU7802_CTRL2, ctrl2_value);

    // Wait for calibration to complete
    do {
        ReadRegister(NAU7802_CTRL2, &ctrl2_value);
    } while (ctrl2_value & (1 << 2)); // Wait until CALS bit is cleared

    // Check for calibration error
    if (ctrl2_value & (1 << 3)) {
        printf("I2C:NAU7802:Calibration Error:CTRL2:0x%02X\n\n",ctrl2_value );
    } else {
        printf("Calibration Successful:CTRL2:0x%02X\n",ctrl2_value);

    }

}

long NAU7802_InitialOffsetFinder(void) {

    val = 0; // Reset val to zero
    count = 0; // Reset count to zero

    HAL_Delay(100);

	for(int i = 0; i<2000; i++){
	int32_t adc_value = NAU7802_Read_ADC();
    count++;
    val = ((count - 1) / count) * val + (1 / count) * adc_value;
    HAL_Delay(1);
	}

	return val;

}


void Check_I2C_Error()
{
    uint32_t errorCode = HAL_I2C_GetError(&hi2c1); // Get the I2C error flags

    if (errorCode == HAL_I2C_ERROR_NONE) {
        printf("No error detected.\n");
    } else {
        printf("I2C Error Detected: 0x%08lx\n", errorCode);

        if (errorCode & HAL_I2C_ERROR_BERR) {
            printf("Bus Error.\n");
        }
        if (errorCode & HAL_I2C_ERROR_ARLO) {
            printf("Arbitration Lost.\n");
        }
        if (errorCode & HAL_I2C_ERROR_AF) {
            printf("Acknowledge Failure.\n");
        }
        if (errorCode & HAL_I2C_ERROR_OVR) {
            printf("Overrun/Underrun.\n");
        }
        if (errorCode & HAL_I2C_ERROR_DMA) {
            printf("DMA Transfer Error.\n");
        }
        if (errorCode & HAL_I2C_ERROR_TIMEOUT) {
            printf("Timeout Error.\n");
        }
        if (errorCode & HAL_I2C_ERROR_SIZE) {
            printf("Size Management Error.\n");
        }
    }
}







