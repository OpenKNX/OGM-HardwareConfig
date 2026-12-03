#pragma once
// Generated from the device registry (devices/*.json). Do not edit.

#ifdef DEVICE_QUINLED_DIG_QUAD_V4_WIFI
    #define DEVICE_HW_ID 0x2123
    #define DEVICE_ID "QuinLED-Dig-Quad-V4-WiFi"
    #define DEVICE_NAME "QuinLED Dig-Quad V4 (WiFi)"
    #define DEVICE_THIRD_PARTY
    #define HW_INFO_LOGO "HardwareConfig/Others/QuinLed/logo.png"
    #ifndef SERIAL_DEBUG
        #define SERIAL_DEBUG Serial
    #endif
    #ifndef PROG_LED_PIN
        #define PROG_LED_PIN (-1)
        #ifndef PROG_LED_PIN_ACTIVE_ON
            #define PROG_LED_PIN_ACTIVE_ON HIGH
        #endif
    #endif
    #ifndef PROG_BUTTON_PIN
        #define PROG_BUTTON_PIN 37
    #endif
    #define HW_PORT_COUNT 5
    #define HW_PORT_1_GPIO 2
    #define HW_PORT_1_LABEL "IO2 (LED 1)"
    #define HW_PORT_2_GPIO 4
    #define HW_PORT_2_LABEL "IO4 (LED 2)"
    #define HW_PORT_3_GPIO 12
    #define HW_PORT_3_LABEL "IO12 (LED 3)"
    #define HW_PORT_4_GPIO 14
    #define HW_PORT_4_LABEL "IO14 (LED 4)"
    #define HW_PORT_5_GPIO 32
    #define HW_PORT_5_LABEL "IO32 (Relais)"
    #ifndef KNX_IP_WIFI
        #define KNX_IP_WIFI
    #endif
    #define QUINLED_AUDIO_INPUT_GPIO 36
    #define QUINLED_BUTTON_GPIO 37
    #define QUINLED_ESP32_AE_PLUS 0
    #define QUINLED_HAS_AUDIO_INPUT 1
    #define QUINLED_HAS_ETHERNET 0
    #define QUINLED_I2C_SCL_GPIO 3
    #define QUINLED_I2C_SDA_GPIO 1
    #define QUINLED_I2S_SD_GPIO 38
    #define QUINLED_I2S_WS_GPIO 5
    #define QUINLED_LED_DATA1_GPIO 2
    #define QUINLED_LED_DATA2_GPIO 4
    #define QUINLED_LED_DATA3_GPIO 12
    #define QUINLED_LED_DATA4_GPIO 14
    #define QUINLED_LED_PORT_COUNT 4
    #define QUINLED_Q1_GPIO 32
    #define QUINLED_Q2_GPIO 33
    #define QUINLED_Q3_GPIO 13
    #define QUINLED_Q4_GPIO 15
    #define QUINLED_RELAY1_GPIO QUINLED_Q1_GPIO
    #define QUINLED_RELAY_COUNT 1
    #define QUINLED_TEMPERATURE_SENSOR_1WIRE_GPIO 20
#endif
