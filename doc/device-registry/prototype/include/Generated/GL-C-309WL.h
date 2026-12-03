#pragma once
// Generated from the device registry (devices/*.json). Do not edit.

#ifdef DEVICE_GL_C_309WL
    #define DEVICE_HW_ID 0x2000
    #define DEVICE_ID "GL-C-309WL"
    #define DEVICE_NAME "Gledopto GL-C-309WL ESP32"
    #define DEVICE_THIRD_PARTY
    #define HW_INFO_LOGO "HardwareConfig/Others/Gledopto/logo.png"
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
        #define KNX_UART_RX_PIN 36
    #endif
    #ifndef KNX_UART_TX_PIN
        #define KNX_UART_TX_PIN 3
    #endif
    #if !defined(KNX_IP_LAN) && !defined(KNX_IP_WIFI)
        #define KNX_IP_WIFI
    #endif
    #ifndef PROG_LED_PIN
        #define PROG_LED_PIN (-1)
        #ifndef PROG_LED_PIN_ACTIVE_ON
            #define PROG_LED_PIN_ACTIVE_ON HIGH
        #endif
    #endif
    #ifndef PROG_BUTTON_PIN
        #define PROG_BUTTON_PIN 0
    #endif
    #define HW_PORT_COUNT 3
    #define HW_PORT_1_GPIO 16
    #define HW_PORT_1_LABEL "IO16 (LED Primary)"
    #define HW_PORT_2_GPIO 2
    #define HW_PORT_2_LABEL "IO2 (LED Secondary)"
    #define HW_PORT_3_GPIO 12
    #define HW_PORT_3_LABEL "IO12 (Relais)"
    #define GLEDOPTO_BUTTON_GPIO 0
    #define GLEDOPTO_LED_DATA1_GPIO 16
    #define GLEDOPTO_LED_DATA2_GPIO 2
    #define GLEDOPTO_RELAIS1_GPIO 12
#endif
