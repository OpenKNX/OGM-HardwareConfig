#pragma once
// Generated from the device registry (devices/*.json). Do not edit.

#ifdef DEVICE_QUINLED_DIG_QUAD_V3_ETHERNET
    #define DEVICE_HW_ID 0x2121
    #define DEVICE_ID "QuinLED-Dig-Quad-V3-Ethernet"
    #define DEVICE_NAME "QuinLED Dig-Quad V3 (Ethernet)"
    #define DEVICE_THIRD_PARTY
    #define HW_INFO_LOGO "HardwareConfig/Others/QuinLed/logo.png"
    #ifndef DEVICE_FLASH_SIZE_MB
        #define DEVICE_FLASH_SIZE_MB 4
    #endif
    #ifndef SERIAL_DEBUG
        #define SERIAL_DEBUG Serial
    #endif
    #if !defined(KNX_IP_LAN) && !defined(KNX_IP_WIFI)
        #define KNX_IP_LAN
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
    #ifndef ETH_PHY_TYPE
        #define ETH_PHY_TYPE ETH_PHY_LAN8720
    #endif
    #ifndef ETH_PHY_ADDR
        #define ETH_PHY_ADDR 0
    #endif
    #ifndef ETH_PHY_MDC
        #define ETH_PHY_MDC 23
    #endif
    #ifndef ETH_PHY_MDIO
        #define ETH_PHY_MDIO 18
    #endif
    #ifndef ETH_PHY_POWER
        #define ETH_PHY_POWER 5
    #endif
    #ifndef ETH_CLK_MODE
        #define ETH_CLK_MODE ETH_CLOCK_GPIO17_OUT
    #endif
    #define HW_PORT_COUNT 5
    #define HW_PORT_1_GPIO 16
    #define HW_PORT_1_LABEL "IO16 (LED 1)"
    #define HW_PORT_2_GPIO 3
    #define HW_PORT_2_LABEL "IO3 (LED 2)"
    #define HW_PORT_3_GPIO 1
    #define HW_PORT_3_LABEL "IO1 (LED 3)"
    #define HW_PORT_4_GPIO 4
    #define HW_PORT_4_LABEL "IO4 (LED 4)"
    #define HW_PORT_5_GPIO 15
    #define HW_PORT_5_LABEL "IO15 (Relais)"
    #define QUINLED_AUDIO_INPUT_GPIO 36
    #define QUINLED_BUTTON_GPIO 0
    #define QUINLED_ESP32_AE_PLUS 0
    #define QUINLED_ETHERNET_CLK_MODE 17
    #define QUINLED_ETHERNET_CRS_DV_GPIO 27
    #define QUINLED_ETHERNET_MDC_GPIO 23
    #define QUINLED_ETHERNET_MDIO_GPIO 18
    #define QUINLED_ETHERNET_POWER_GPIO 5
    #define QUINLED_ETHERNET_RXD0_GPIO 25
    #define QUINLED_ETHERNET_RXD1_GPIO 26
    #define QUINLED_ETHERNET_TXD0_GPIO 19
    #define QUINLED_ETHERNET_TXD1_GPIO 22
    #define QUINLED_ETHERNET_TX_EN_GPIO 21
    #define QUINLED_HAS_AUDIO_INPUT 0
    #define QUINLED_HAS_ETHERNET 1
    #define QUINLED_IR_GPIO (-1)
    #define QUINLED_LED_DATA1_GPIO 16
    #define QUINLED_LED_DATA2_GPIO 3
    #define QUINLED_LED_DATA3_GPIO 1
    #define QUINLED_LED_DATA4_GPIO 4
    #define QUINLED_LED_PORT_COUNT 4
    #define QUINLED_Q1_GPIO 15
    #define QUINLED_Q2_GPIO 12
    #define QUINLED_Q3_GPIO 2
    #define QUINLED_Q4_GPIO 4
    #define QUINLED_RELAY1_GPIO QUINLED_Q1_GPIO
    #define QUINLED_RELAY_COUNT 1
    #define QUINLED_TEMPERATURE_SENSOR_1WIRE_GPIO 13
#endif
