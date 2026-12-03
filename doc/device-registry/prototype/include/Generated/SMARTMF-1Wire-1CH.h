#pragma once
// Generated from the device registry (devices/*.json). Do not edit.

#ifdef DEVICE_SMARTMF_1WIRE_1CH
    #define DEVICE_HW_ID 0x2306
    #define DEVICE_ID "SMARTMF-1Wire-1CH"
    #define DEVICE_NAME "Smart-MF 1-Wire Gateway 1CH"
    #define DEVICE_THIRD_PARTY
    #define HW_INFO_LOGO "HardwareConfig/Others/Smart-MF/logo.png"
    #define KNX_UART_NUM 0
    #define KNX_UART_RX_PIN 17
    #define KNX_UART_TX_PIN 16
    #define PROG_LED_PIN 1
    #define PROG_LED_PIN_ACTIVE_ON HIGH
    #define PROG_BUTTON_PIN 0
    #define SAVE_INTERRUPT_PIN 29
    #define COUNT_1WIRE_BUSMASTER 1
    #define COUNT_1WIRE_CHANNEL 30
    #define DEVICE_SMARTMF_1TE_REG_BASE
    #define I2C_1WIRE_DEVICE_ADDRESSS 0x18
    #define I2C_BUS_1WIRE Wire1
    #define I2C_SCL_1WIRE_PIN 15
    #define I2C_SCL_PIN 21
    #define I2C_SDA_1WIRE_PIN 14
    #define I2C_SDA_PIN 20
    #define I2C_WIRE Wire
    #define ONEWIRE_5V_ENABLE 5
    #define ONEWIRE_5V_SHORT 4
#endif
