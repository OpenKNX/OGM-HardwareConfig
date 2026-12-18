#pragma once
/**
 * OpenKNX Hardware definition header file
 * 
 * File: misc.h
 * Hardware: OpenKNX Miscellanous Hardware
 * Responsible: OpenKNX
 *
 *
 * More info about the Hardware visit: https://wiki.OpenKNX.de
 *
 * ATTENTION:
 *    Do not include this file directly.
 *    It will be included by the HardwareConfig.h file.
 */


// PiPico-BCU-Connector
// https://github.com/OpenKNX/OpenKNX/wiki/PiPico-BCU-Connector
    #ifdef DEVICE_PIPICO_BCU_CONNECTOR
        #define DEVICE_HW_ID 0x1F00
        #define DEVICE_ID "PiPico-BCU-Connector"
        #define DEVICE_NAME "OpenKNX PiPico BCU Connector"

        #define PROG_LED_PIN 21
        #define PROG_LED_PIN_ACTIVE_ON HIGH
        #define PROG_BUTTON_PIN 22
        #define SAVE_INTERRUPT_PIN 20
        #define KNX_SERIAL Serial1
        #define KNX_UART_NUM 0
        #define KNX_UART_RX_PIN 1
        #define KNX_UART_TX_PIN 0
    #endif

    // PiPico-BCU-Connector
// https://github.com/OpenKNX/OpenKNX/wiki/PiPico-BCU-Connector
    #ifdef DEVICE_PIPICO2_BCU_CONNECTOR
        #define DEVICE_HW_ID 0x1F01
        #define DEVICE_ID "PiPico2-BCU-Connector"
        #define DEVICE_NAME "OpenKNX PiPico2 BCU Connector"

        #define PROG_LED_PIN 21
        #define PROG_LED_PIN_ACTIVE_ON HIGH
        #define PROG_BUTTON_PIN 22
        #define SAVE_INTERRUPT_PIN 20
        #define KNX_SERIAL Serial1
        #define KNX_UART_NUM 0
        #define KNX_UART_RX_PIN 1
        #define KNX_UART_TX_PIN 0
    #endif

// LED-Dimmer PWM 6TE 16CH 48V (Hardware: morpheus80)
// DEVICE_ID and DEVICE_NAME are preliminary, DEVICE_NR is not assigned yet
    #ifdef DEVICE_LED_DIMMER_PWM_6TE_16CH_48V
        #define DEVICE_ID "DIM-PWM-ERG6-16CH-48V"
        #define DEVICE_NAME "LED-Dimmer PWM 6TE 16CH 48V"

        #define PROG_LED_PIN 25
        #define PROG_LED_PIN_ACTIVE_ON HIGH
        #define PROG_BUTTON_PIN 23
        #define INFO_LED_PIN 24
        #define INFO_LED_PIN_ACTIVE_ON HIGH
        #define SAVE_INTERRUPT_PIN_HWV1 3 // taken over unchanged, not used by the firmware (SAVE_INTERRUPT_PIN would enable it)
        #define KNX_SERIAL Serial1
        #define KNX_UART_NUM 0
        #define KNX_UART_RX_PIN 1
        #define KNX_UART_TX_PIN 0

        // PWM driver PCA9685, 16 channels, on I2C
        #define LED_PCA9685_WIRE Wire
        #define LED_PCA9685_SDA_PIN 28
        #define LED_PCA9685_SCL_PIN 29
        #define LED_PCA9685_ADDR 0x40
    #endif
