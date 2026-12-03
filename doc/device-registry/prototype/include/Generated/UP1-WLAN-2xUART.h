#pragma once
// Generated from the device registry (devices/*.json). Do not edit.

#ifdef DEVICE_UP1_WLAN_2XUART
    #define DEVICE_HW_ID 0x1223
    #define DEVICE_ID "UP1-WLAN-2xUART"
    #define DEVICE_NAME "OpenKNX UP1 WLAN UART Gateway"
    #define HW_INFO_TEXT "UP1-Gerät mit XIAO ESP32-S3 (WLAN): zwei UART-Schnittstellen (je RX/TX) und I2C-Anschluss; in der Variante mit BCU zusätzlich KNX über TP."
    #define PROG_LED_PIN D8
    #define PROG_LED_PIN_ACTIVE_ON HIGH
    #define PROG_BUTTON_PIN D7
    #define SAVE_INTERRUPT_PIN D6
    #define SAVE_POWER_PIN D9
    #define SAVE_POWER_PIN_POWER_OFF LOW
    #define SAVE_POWER_PIN_POWER_ON HIGH
    #define I2C_SCL_PIN (D1)
    #define I2C_SDA_PIN (D0)
    #define I2C_WIRE Wire
    #define UART1_RX_PIN (D2)
    #define UART1_TX_PIN (D4)
    #define UART2_RX_PIN (D3)
    #define UART2_TX_PIN (D5)
    #include "HardwareConfig/Code/UP1-WLAN-2xUART.h"
#endif
