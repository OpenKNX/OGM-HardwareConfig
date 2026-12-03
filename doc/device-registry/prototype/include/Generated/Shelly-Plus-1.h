#pragma once
// Generated from the device registry (devices/*.json). Do not edit.

#ifdef DEVICE_SHELLY_PLUS_1
    #define DEVICE_HW_ID 0x2500
    #define DEVICE_ID "Shelly-Plus-1"
    #define DEVICE_NAME "Shelly Plus 1"
    #define DEVICE_THIRD_PARTY
    #define HW_INFO_TEXT "Shelly Plus 1: 1 Relais (potentialfrei), 1 Schalteingang, Gerätetemperatur. KNX über WLAN."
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
        #define PROG_BUTTON_PIN SHELLY_BUTTON_GPIO
        #ifndef PROG_BUTTON_PIN_INTERRUPT_ON
            #define PROG_BUTTON_PIN_INTERRUPT_ON FALLING
        #endif
    #endif
    #define OPENKNX_BI_GPIO_COUNT 1
    #define OPENKNX_BI_GPIO_PINS 4
    #define HW_TEMP_SENSOR
    #define HW_RELAY_COUNT 1
    #define HW_RELAY_1_GPIO 26
    #define HW_RELAY_1_LABEL "O1"
    #define SHELLY_ADDON_ANALOG_GPIO 3
    #define SHELLY_ADDON_DATA_IN_GPIO 1
    #define SHELLY_ADDON_DATA_OUT_GPIO 0
    #define SHELLY_ADDON_DIGITAL_GPIO 19
    #ifndef SHELLY_BUTTON_GPIO
        #define SHELLY_BUTTON_GPIO 25
    #endif
    #define SHELLY_NTC_GPIO 32
    #define SHELLY_RELAY_ACTIVE_ON HIGH
    #define SHELLY_SUPPLY_SENSE_GPIO 33
#endif
