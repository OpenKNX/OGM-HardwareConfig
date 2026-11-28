#pragma once
// Generated from the device registry (devices/*.json). Do not edit.

#ifdef DEVICE_QUINLED_DIG2GO
    #define DEVICE_HW_ID 0x2100
    #define DEVICE_ID "QuinLED-Dig2Go"
    #define DEVICE_NAME "QuinLED Dig2Go"
    #define DEVICE_THIRD_PARTY
    #define HW_INFO_LOGO "HardwareConfig/Others/QuinLed/logo.png"
    #ifndef DEVICE_FLASH_SIZE_MB
        #define DEVICE_FLASH_SIZE_MB 4
    #endif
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
        #define PROG_BUTTON_PIN 0
    #endif
    #define HW_PORT_COUNT 2
    #define HW_PORT_1_GPIO 16
    #define HW_PORT_1_LABEL "IO16 (LED 1)"
    #define HW_PORT_2_GPIO 12
    #define HW_PORT_2_LABEL "IO12 (Relais)"
    #define HW_RELAY_COUNT 1
    #define HW_RELAY_1_GPIO 12
    #define HW_RELAY_1_LABEL "IO12 (Relais)"
    #define QUINLED_ADC_GPIO QUINLED_EXTRA4_GPIO
    #define QUINLED_BUTTON_GPIO 0
    #define QUINLED_EXTRA1_GPIO 21
    #define QUINLED_EXTRA2_GPIO 22
    #define QUINLED_EXTRA3_GPIO 23
    #define QUINLED_EXTRA4_GPIO 25
    #ifndef QUINLED_HAS_AUDIO_INPUT
        #define QUINLED_HAS_AUDIO_INPUT 0
    #endif
    #ifndef QUINLED_HAS_IR
        #define QUINLED_HAS_IR 0
    #endif
    #define QUINLED_I2C_SCL_GPIO QUINLED_EXTRA2_GPIO
    #define QUINLED_I2C_SDA_GPIO QUINLED_EXTRA1_GPIO
    #define QUINLED_I2S_SCK_GPIO 18
    #define QUINLED_I2S_SD_GPIO 19
    #define QUINLED_I2S_WS_GPIO 4
    #define QUINLED_IR_GPIO 5
    #define QUINLED_LED_DATA1_GPIO 16
    #define QUINLED_LED_PORT_COUNT 1
    #define QUINLED_RELAY1_GPIO 12
    #define QUINLED_RELAY_COUNT 1
#endif
