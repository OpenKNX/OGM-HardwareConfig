#pragma once
// Generated from the device registry (devices/*.json). Do not edit.

#ifdef DEVICE_AB_SMARTHOUSE_ESP32_P4_1TP_V14
    #define DEVICE_HW_ID 0x2407
    #define DEVICE_ID "AB-IP-1TP-V14"
    #define DEVICE_NAME "AB-SmartHouse IP with 1x TP V1.4"
    #define HARDWARE_NAME "AB-IP-1TP-V14"
    #define DEVICE_THIRD_PARTY
    #define HW_INFO_LOGO "HardwareConfig/Others/AB-SmartHouse/logo.png"
    #define KNX_UART_NUM 0
    #define KNX_UART_RX_PIN 11
    #define KNX_UART_TX_PIN 12
    #define PROG_LED_PIN 19
    #define PROG_LED_PIN_ACTIVE_ON HIGH
    #define PROG_BUTTON_PIN 18
    #define PROG_BUTTON_PIN_INTERRUPT_ON FALLING
    #define SAVE_INTERRUPT_PIN 33
    #define OPENKNX_GPIO_NUM 1
    #define OPENKNX_GPIO_TYPES OPENKNX_GPIO_T_PCA9554
    #define OPENKNX_GPIO_ADDRS 0x20
    #define OPENKNX_GPIO_INTS 23
    #define OPENKNX_GPIO_WIRE Wire
    #define OPENKNX_GPIO_CLOCK 400000
    #define OPENKNX_GPIO_SDA 21
    #define OPENKNX_GPIO_SCL 22
    #define ETH_PHY_RST 51
    #define FRONT_GA_LED_PIN 0x0103
    #define FRONT_GA_SWT_PIN 0x0100
    #define FRONT_IP_ACTIVE_LED_PIN 0x0107
    #define FRONT_IP_FAULT_LED_PIN 0x0106
    #define FRONT_LED_PIN_ACTIVE_ON HIGH
    #define FRONT_PA_LED_PIN 0x0102
    #define FRONT_PA_SWT_PIN 0x0101
    #define FRONT_SWT_PIN_ACTIVE_ON LOW
    #define FRONT_TP_ACTIVE_LED_PIN 0x0104
    #define FRONT_TP_FAULT_LED_PIN 0x0105
    #define INFO_LED_PIN 20
    #define INFO_LED_PIN_ACTIVE_ON HIGH
    #define KNX_ANAOUT_PIN 53
    #define KNX_CSB_UC1_PIN 13
    #define KNX_MODE1_PIN 16
    #define KNX_MODE2_PIN 15
    #define KNX_RESETB_PIN 32
    #define KNX_SCK_UC2_PIN 10
    #define KNX_TREQ_PIN 14
    #define KNX_TRIG_PIN 17
    #include "HardwareConfig/Code/AB-IP-1TP-V14.h"
#endif
