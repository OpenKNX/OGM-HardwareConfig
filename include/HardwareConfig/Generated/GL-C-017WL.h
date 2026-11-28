#pragma once
// Generated from the device registry (devices/*.json). Do not edit.

#ifdef DEVICE_GL_C_017WL
    #define DEVICE_HW_ID 0x2001
    #define DEVICE_ID "GL-C-017WL"
    #define DEVICE_NAME "Gledopto GL-C-017WL ESP32"
    #define DEVICE_THIRD_PARTY
    #define HW_INFO_TEXT "ESP32-Controller von Gledopto mit 4 LED-Ausgängen und eingebautem Relais (IO18). KNX über IP per WLAN."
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
        #define PROG_BUTTON_PIN 17
    #endif
    #define HW_PORT_COUNT 6
    #define HW_PORT_1_GPIO 16
    #define HW_PORT_1_LABEL "IO16 (LED 1)"
    #define HW_PORT_2_GPIO 12
    #define HW_PORT_2_LABEL "IO12 (LED 2)"
    #define HW_PORT_3_GPIO 4
    #define HW_PORT_3_LABEL "IO4 (LED 3)"
    #define HW_PORT_4_GPIO 2
    #define HW_PORT_4_LABEL "IO2 (LED 4)"
    #define HW_PORT_5_GPIO 13
    #define HW_PORT_5_LABEL "IO13 (Relais)"
    #define HW_PORT_6_GPIO 18
    #define HW_PORT_6_LABEL "IO18 (Onboard Relais)"
    #define HW_RELAY_COUNT 1
    #define HW_RELAY_1_GPIO 18
    #define HW_RELAY_1_LABEL "IO18 (Onboard Relais)"
    #define GLEDOPTO_BUTTON_GPIO 17
    #define GLEDOPTO_LED_DATA1_GPIO 16
    #define GLEDOPTO_LED_DATA2_GPIO 12
    #define GLEDOPTO_LED_DATA3_GPIO 4
    #define GLEDOPTO_LED_DATA4_GPIO 2
    #define GLEDOPTO_MIC_SD_GPIO 32
    #define GLEDOPTO_MIC_WS_GPIO 15
    #define GLEDOPTO_RELAIS1_GPIO 13
    #define GLEDOPTO_RELAIS2_GPIO 18
#endif
