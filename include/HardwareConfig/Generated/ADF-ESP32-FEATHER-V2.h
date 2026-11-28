#pragma once
// Generated from the device registry (devices/*.json). Do not edit.

#ifdef DEVICE_ADAFRUIT_ESP32_FEATHER_V2
    #define DEVICE_HW_ID 0x2200
    #define DEVICE_ID "ADF-ESP32-FEATHER-V2"
    #define DEVICE_NAME "Adafruit ESP32 Feather V2"
    #define DEVICE_THIRD_PARTY
    #define HW_INFO_LOGO "HardwareConfig/Others/Adafruit/logo.png"
    #ifndef SERIAL_DEBUG
        #define SERIAL_DEBUG Serial
    #endif
    #ifndef KNX_SERIAL
        #define KNX_SERIAL Serial1
    #endif
    #ifndef KNX_UART_NUM
        #define KNX_UART_NUM 1
    #endif
    #ifndef KNX_UART_RX_PIN
        #define KNX_UART_RX_PIN 34
    #endif
    #ifndef KNX_UART_TX_PIN
        #define KNX_UART_TX_PIN 25
    #endif
    #if !defined(KNX_IP_LAN) && !defined(KNX_IP_WIFI)
        #define KNX_IP_WIFI
    #endif
    #ifndef PROG_LED_PIN
        #define PROG_LED_PIN LED_BUILTIN
        #ifndef PROG_LED_PIN_ACTIVE_ON
            #define PROG_LED_PIN_ACTIVE_ON HIGH
        #endif
    #endif
    #ifndef PROG_BUTTON_PIN
        #define PROG_BUTTON_PIN 38
    #endif
    #ifndef OPENKNX_SERIALLED_PIN
        #define OPENKNX_SERIALLED_PIN 0
    #endif
    #ifndef OPENKNX_SERIALLED_POWER_PIN
        #define OPENKNX_SERIALLED_POWER_PIN 2
    #endif
    #define OPENKNX_LEDCOLOR_CALIBRATION {10, 10, 10}
    #ifndef OPENKNX_INFOLED1_DEFAULT
        #define OPENKNX_INFOLED1_DEFAULT 10
    #endif
    #ifndef PROG_LED_PIN2_ACTIVE_ON
        #define PROG_LED_PIN2_ACTIVE_ON HIGH
    #endif
    #ifndef PROG_LED_PIN3_ACTIVE_ON
        #define PROG_LED_PIN3_ACTIVE_ON HIGH
    #endif
    #include "HardwareConfig/Code/ADF-ESP32-FEATHER-V2.h"
#endif
