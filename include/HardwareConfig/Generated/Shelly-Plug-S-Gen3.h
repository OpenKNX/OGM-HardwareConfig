#pragma once
// Generated from the device registry (devices/*.json). Do not edit.

#ifdef DEVICE_SHELLY_PLUG_S_GEN3
    #define DEVICE_HW_ID 0x2511
    #define DEVICE_ID "Shelly-Plug-S-Gen3"
    #define DEVICE_NAME "Shelly Plug S MTR Gen3"
    #define DEVICE_THIRD_PARTY
    #define HW_INFO_TEXT "Shelly Plug S MTR Gen3: Zwischenstecker, 1 Relais, Leistungsmessung, Gerätetemperatur, LED-Ring. KNX über WLAN."
    #define HW_INFO_URL "https://www.shelly.com"
    #define HW_INFO_LOGO "HardwareConfig/Others/Shelly/logo.png"
    #ifndef DEVICE_FLASH_SIZE_MB
        #define DEVICE_FLASH_SIZE_MB 8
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
        #define PROG_BUTTON_PIN 18
        #ifndef PROG_BUTTON_PIN_INTERRUPT_ON
            #define PROG_BUTTON_PIN_INTERRUPT_ON FALLING
        #endif
    #endif
    #define HW_POWER_METER
    #define HW_TEMP_SENSOR
    #define HW_RELAY_COUNT 1
    #define HW_RELAY_1_GPIO 4
    #define HW_RELAY_1_LABEL "O1"
    #define SHELLY_BL0942_RX_GPIO 6
    #define SHELLY_BL0942_TX_GPIO 7
    #define SHELLY_BUTTON_GPIO 18
    #define SHELLY_LED_RING_GPIO 5
    #define SHELLY_NTC_GPIO 3
    #define SHELLY_PM_BL0942
    #define SHELLY_RELAY_ACTIVE_ON HIGH
#endif
