#pragma once
// Generated from the device registry (devices/*.json). Do not edit.

#ifdef DEVICE_QUINLED_DIG_UNO_V3_WIFI_AE_PLUS
    #define DEVICE_HW_ID 0x2112
    #define DEVICE_ID "QuinLED-Dig-Uno-V3-WiFi-AE-Plus"
    #define DEVICE_NAME "QuinLED Dig-Uno V3 (WiFi + AE_Plus)"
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
        #define PROG_BUTTON_PIN 33
    #endif
    #define HW_PORT_COUNT 6
    #define HW_PORT_1_GPIO 16
    #define HW_PORT_1_LABEL "IO16 (LED 1)"
    #define HW_PORT_2_GPIO 3
    #define HW_PORT_2_LABEL "IO3 (LED 2)"
    #define HW_PORT_3_GPIO 21
    #define HW_PORT_3_LABEL "IO21 (LED 6 / AE+)"
    #define HW_PORT_4_GPIO 17
    #define HW_PORT_4_LABEL "IO17 (LED 7 / AE+)"
    #define HW_PORT_5_GPIO 22
    #define HW_PORT_5_LABEL "IO22 (LED 8 / AE+)"
    #define HW_PORT_6_GPIO 15
    #define HW_PORT_6_LABEL "IO15 (Relais)"
    #define QUINLED_ADC_GPIO 36
    #define QUINLED_AUDIO_INPUT_GPIO QUINLED_ADC_GPIO
    #define QUINLED_BUTTON_GPIO 33
    #define QUINLED_DS18B20_GPIO 13
    #define QUINLED_ESP32_AE_PLUS 1
    #define QUINLED_EXTRA1_GPIO QUINLED_Q2_GPIO
    #define QUINLED_EXTRA2_GPIO QUINLED_Q3_GPIO
    #define QUINLED_EXTRA3_GPIO QUINLED_Q4_GPIO
    #define QUINLED_HAS_AUDIO_INPUT 1
    #define QUINLED_HAS_ETHERNET 0
    #define QUINLED_I2S_SCK_GPIO 32
    #define QUINLED_I2S_SD_GPIO 25
    #define QUINLED_I2S_WS_GPIO 27
    #define QUINLED_IR_GPIO 26
    #define QUINLED_LED_DATA1_GPIO 16
    #define QUINLED_LED_DATA2_GPIO 3
    #define QUINLED_LED_DATA6_GPIO 21
    #define QUINLED_LED_DATA7_GPIO 17
    #define QUINLED_LED_DATA8_GPIO 22
    #define QUINLED_LED_PORT_COUNT 2
    #define QUINLED_Q1_GPIO 15
    #define QUINLED_Q2_GPIO 12
    #define QUINLED_Q3_GPIO 2
    #define QUINLED_Q4_GPIO 32
    #define QUINLED_RELAY1_GPIO QUINLED_Q1_GPIO
    #define QUINLED_RELAY_COUNT 1
    #define QUINLED_SDCARD_CLK_GPIO 18
    #define QUINLED_SDCARD_CS_GPIO 5
    #define QUINLED_SDCARD_DI_GPIO 23
    #define QUINLED_SDCARD_DO_GPIO 19
    #define QUINLED_TEMP_SENSOR_GPIO QUINLED_DS18B20_GPIO
#endif
