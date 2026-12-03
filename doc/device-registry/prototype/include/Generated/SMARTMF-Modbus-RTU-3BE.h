#pragma once
// Generated from the device registry (devices/*.json). Do not edit.

#ifdef DEVICE_SMARTMF_MODBUS_RTU_3BE
    #define DEVICE_HW_ID 0x230A
    #define DEVICE_ID "SMARTMF-Modbus-RTU-3BE"
    #define DEVICE_NAME "Smart-MF Modbus-RTU Gateway"
    #define DEVICE_THIRD_PARTY
    #define HW_INFO_LOGO "HardwareConfig/Others/Smart-MF/logo.png"
    #define KNX_UART_NUM 0
    #define KNX_UART_RX_PIN 1
    #define KNX_UART_TX_PIN 0
    #define PROG_LED_PIN 11
    #define PROG_LED_PIN_ACTIVE_ON HIGH
    #define PROG_BUTTON_PIN 14
    #define SAVE_INTERRUPT_PIN 8
    #define INFO1_LED_PIN 10
    #define INFO1_LED_PIN_ACTIVE_ON HIGH
    #define OPENKNX_GPIO_NUM 1
    #define OPENKNX_GPIO_TYPES OPENKNX_GPIO_T_TCA9555
    #define OPENKNX_GPIO_ADDRS 0x22
    #define OPENKNX_GPIO_INTS 0xFF
    #define OPENKNX_GPIO_WIRE Wire
    #define OPENKNX_GPIO_CLOCK 400000
    #define OPENKNX_GPIO_SDA 12
    #define OPENKNX_GPIO_SCL 13
    #define DEVICE_SMARTMF_2TE_FRONT
    #define RS485_SERIAL Serial2
    #define SMARTMF_BE1_PIN 25
    #define SMARTMF_BE2_PIN 27
    #define SMARTMF_BE3_PIN 26
    #define SMARTMF_HARDWARE_REVISION_ID1_PIN 2
    #define SMARTMF_HARDWARE_REVISION_ID2_PIN 3
    #define SMARTMF_HARDWARE_REVISION_ID3_PIN 15
    #define SMARTMF_LED01 0x0104
    #define SMARTMF_LED02 0x0103
    #define SMARTMF_LED03 0x0102
    #define SMARTMF_LED04 0x0101
    #define SMARTMF_LED05 0x0100
    #define SMARTMF_MODBUS_DIR_PIN 24
    #define SMARTMF_MODBUS_RX_PIN 5
    #define SMARTMF_MODBUS_TX_PIN 4
    #include "HardwareConfig/Code/SMARTMF-Modbus-RTU-3BE.h"
#endif
