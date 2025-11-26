/**
 * @file main.c
 *
 * @brief Main source code for the PMOD_Color program.
 *
 * This file contains the main entry point for the PMOD_Color program,
 * which is used to demonstrate the PMOD_Color driver.
 *
 * It interfaces with the PMOD Color sensor module, which uses the I2C communication protocol.
 *  - Product Link: https://digilent.com/shop/pmod-color-color-sensor-module/
 *  - Reference Manual: https://digilent.com/reference/reference/pmod/pmodcolor/reference-manual
 *  - AMS TCS34725 Datasheet: https://ams.com/documents/20143/36005/TCS3472_DS000390_3-00.pdf
 *
 * The following connections must be made:
 *  - PMOD COLOR IO1 / ~INT     (Pin 1)     <-->  Not Connected
 *  - PMOD COLOR IO2 / LED_EN   (Pin 2)     <-->  MSP432 LaunchPad Pin P8.3
 *  - PMOD COLOR SCL            (Pin 3)     <-->  MSP432 LaunchPad Pin P6.5 (SCL)
 *  - PMOD COLOR SDA            (Pin 4)     <-->  MSP432 LaunchPad Pin P6.4 (SDA)
 *  - PMOD COLOR GND            (Pin 5)     <-->  MSP432 LaunchPad GND
 *  - PMOD COLOR VCC            (Pin 6)     <-->  MSP432 LaunchPad VCC (3.3V)
 *
 * @author Aaron Nanas
 *
 */

#include <stdint.h>
#include <math.h>
#include "msp.h"
#include "inc/Clock.h"
#include "inc/CortexM.h"
#include "inc/EUSCI_A0_UART.h"
#include "inc/PMOD_Color.h"

int main(void)
{
    // Ensure that interrupts are disabled during initialization
    DisableInterrupts();

    // Initialize the 48 MHz Clock
    Clock_Init48MHz();

    // Initialize EUSCI_A0_UART
    EUSCI_A0_UART_Init_Printf();

    // Initialize the PMOD Color module
    PMOD_Color_Init();

    // Indicate that the PMDO Color module has been initialized and powered on
    printf("PMOD COLOR has been initialized and powered on.\n");

    // Enable the interrupts used by the modules
    EnableInterrupts();

    // Display the PMOD Color Device ID
    printf("PMOD Color Device ID: 0x%02X\n", PMOD_Color_Get_Device_ID());

    // Declare structs for both raw and normalized PMOD Color data
    PMOD_Color_Data pmod_color_data;
    PMOD_Calibration_Data calibration_data;

    pmod_color_data = PMOD_Color_Get_RGBC();
    calibration_data = PMOD_Color_Init_Calibration_Data(pmod_color_data);
    Clock_Delay1us(2400);

    while(1)
    {
        // The on-board LED on the PMOD COLOR module can be controlled using the PMOD_Color_LED_Control function
        // Uncomment the line below if you'd like to see the on-board LED
        // PMOD_Color_LED_Control(PMOD_COLOR_ENABLE_LED);

        // Sample the PMOD COLOR sensor every 50 ms
        pmod_color_data = PMOD_Color_Get_RGBC();
        PMOD_Color_Calibrate(pmod_color_data, &calibration_data);
        pmod_color_data = PMOD_Color_Normalize_Calibration(pmod_color_data, calibration_data);
        printf("r=%04x g=%04x b=%04x\r\n", pmod_color_data.red, pmod_color_data.green, pmod_color_data.blue);
        Clock_Delay1ms(50);
    }
}
