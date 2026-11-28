#pragma once
// Generated from the device registry (devices/*.json). Do not edit.

#ifdef DEVICE_SHELLY_PLUS_I4
    #define DEVICE_HW_ID 0x2504
    #define DEVICE_ID "Shelly-Plus-i4"
    #define DEVICE_NAME "Shelly Plus i4"
    #define DEVICE_THIRD_PARTY
    #define HW_INFO_TEXT "Shelly Plus i4: 4 Schalteingänge, kein Relais. KNX über WLAN."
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
        #define PROG_LED_PIN (-1)
        #ifndef PROG_LED_PIN_ACTIVE_ON
            #define PROG_LED_PIN_ACTIVE_ON HIGH
        #endif
    #endif
    #define OPENKNX_BI_GPIO_COUNT 4
    #define OPENKNX_BI_GPIO_PINS 12, 14, 27, 26
    #define HW_RELAY_COUNT 0
#endif
