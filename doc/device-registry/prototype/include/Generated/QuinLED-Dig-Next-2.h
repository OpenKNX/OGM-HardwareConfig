#pragma once
// Generated from the device registry (devices/*.json). Do not edit.

#ifdef DEVICE_QUINLED_DIG_NEXT_2
    #define DEVICE_HW_ID 0x2140
    #define DEVICE_ID "QuinLED-Dig-Next-2"
    #define DEVICE_NAME "QuinLED Dig-Next 2"
    #define DEVICE_THIRD_PARTY
    #define HW_INFO_LOGO "HardwareConfig/Others/QuinLed/logo.png"
    #define HW_LEVELSHIFTER HW_LEVELSHIFTER_SN74AHCT125
    #ifndef SERIAL_DEBUG
        #define SERIAL_DEBUG Serial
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
        #define PROG_BUTTON_PIN 34
    #endif
    #define HW_PORT_COUNT 6
    #define HW_PORT_1_GPIO 2
    #define HW_PORT_1_LABEL "IO2 (LED 1)"
    #define HW_PORT_2_GPIO 4
    #define HW_PORT_2_LABEL "IO4 (LED 2)"
    #define HW_PORT_3_GPIO 5
    #define HW_PORT_3_LABEL "IO5 (Relais)"
    #define HW_PORT_4_GPIO 20
    #define HW_PORT_4_LABEL "IO20 (5A 1)"
    #define HW_PORT_5_GPIO 21
    #define HW_PORT_5_LABEL "IO21 (10A 1)"
    #define HW_PORT_6_GPIO 22
    #define HW_PORT_6_LABEL "IO22 (5A 2)"
    #define QUINLED_BUTTON2_GPIO 35
    #define QUINLED_BUTTON_GPIO 34
    #define QUINLED_EXTRA1_GPIO 20
    #define QUINLED_EXTRA2_GPIO 21
    #define QUINLED_EXTRA3_GPIO 22
    #ifndef QUINLED_HAS_AUDIO_INPUT
        #define QUINLED_HAS_AUDIO_INPUT 1
    #endif
    #define QUINLED_I2C_SCL_GPIO 14
    #define QUINLED_I2C_SDA_GPIO 15
    #define QUINLED_I2S_SD_GPIO 7
    #define QUINLED_I2S_WS_GPIO 8
    #define QUINLED_LED_DATA1_GPIO 2
    #define QUINLED_LED_DATA2_GPIO 4
    #define QUINLED_LED_PORT_COUNT 2
    #define QUINLED_Q1_GPIO 0
    #define QUINLED_Q2_GPIO 25
    #define QUINLED_Q3_GPIO 32
    #define QUINLED_Q4_GPIO 33
    #define QUINLED_RELAY1_GPIO 5
    #define QUINLED_RELAY_COUNT 1
#endif
