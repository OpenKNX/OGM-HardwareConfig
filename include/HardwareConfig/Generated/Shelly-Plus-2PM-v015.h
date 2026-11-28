#pragma once
// Generated from the device registry (devices/*.json). Do not edit.

#ifdef DEVICE_SHELLY_PLUS_2PM_V015
    #define DEVICE_HW_ID 0x2502
    #define DEVICE_ID "Shelly-Plus-2PM-v015"
    #define DEVICE_NAME "Shelly Plus 2PM (PCB v0.1.5)"
    #define DEVICE_THIRD_PARTY
    #define HW_INFO_TEXT "Shelly Plus 2PM (PCB v0.1.5): 2 Relais oder 1 Jalousie, 2 Schalteingänge, Leistungsmessung, Gerätetemperatur. KNX über WLAN."
    #define HW_INFO_URL "https://www.shelly.com"
    #define HW_INFO_LOGO "HardwareConfig/Others/Shelly/logo.png"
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
        #define PROG_LED_PIN 0
        #ifndef PROG_LED_PIN_ACTIVE_ON
            #define PROG_LED_PIN_ACTIVE_ON LOW
        #endif
    #endif
    #ifndef PROG_BUTTON_PIN
        #define PROG_BUTTON_PIN 27
        #ifndef PROG_BUTTON_PIN_INTERRUPT_ON
            #define PROG_BUTTON_PIN_INTERRUPT_ON FALLING
        #endif
    #endif
    #define OPENKNX_BI_GPIO_COUNT 2
    #define OPENKNX_BI_GPIO_PINS 2, 18
    #define HW_POWER_METER
    #define HW_TEMP_SENSOR
    #define HW_RELAY_COUNT 2
    #define HW_RELAY_1_GPIO 13
    #define HW_RELAY_1_LABEL "O1"
    #define HW_RELAY_2_GPIO 12
    #define HW_RELAY_2_LABEL "O2"
    #define SHELLY_ADE7953_IRQ_GPIO 36
    #define SHELLY_BUTTON_GPIO 27
    #define SHELLY_I2C_SCL_GPIO 25
    #define SHELLY_I2C_SDA_GPIO 33
    #define SHELLY_NTC_GPIO 37
    #define SHELLY_PM_ADE7953
    #define SHELLY_RELAY_ACTIVE_ON HIGH
#endif
