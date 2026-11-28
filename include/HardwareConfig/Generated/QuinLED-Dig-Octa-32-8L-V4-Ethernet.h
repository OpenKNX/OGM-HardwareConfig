#pragma once
// Generated from the device registry (devices/*.json). Do not edit.

#ifdef DEVICE_QUINLED_DIG_OCTA_32_8L_V4_ETHERNET
    #define DEVICE_HW_ID 0x2134
    #define DEVICE_ID "QuinLED-Dig-Octa-32-8L-V4-Ethernet"
    #define DEVICE_NAME "QuinLED Dig-Octa 32-8L V4 (Ethernet)"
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
        #define PROG_BUTTON_PIN 34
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
        #define ETH_PHY_POWER (-1)
    #endif
    #define ETH_CLK_MODE ETH_CLOCK_GPIO0_IN
    #define HW_PORT_COUNT 9
    #define HW_PORT_1_GPIO 1
    #define HW_PORT_1_LABEL "IO1 (LED 1)"
    #define HW_PORT_2_GPIO 2
    #define HW_PORT_2_LABEL "IO2 (LED 2)"
    #define HW_PORT_3_GPIO 3
    #define HW_PORT_3_LABEL "IO3 (LED 3)"
    #define HW_PORT_4_GPIO 4
    #define HW_PORT_4_LABEL "IO4 (LED 4)"
    #define HW_PORT_5_GPIO 5
    #define HW_PORT_5_LABEL "IO5 (LED 5)"
    #define HW_PORT_6_GPIO 12
    #define HW_PORT_6_LABEL "IO12 (LED 6)"
    #define HW_PORT_7_GPIO 13
    #define HW_PORT_7_LABEL "IO13 (LED 7)"
    #define HW_PORT_8_GPIO 14
    #define HW_PORT_8_LABEL "IO14 (LED 8)"
    #define HW_PORT_9_GPIO 33
    #define HW_PORT_9_LABEL "IO33 (Relais)"
    #ifndef KNX_IP_LAN
        #define KNX_IP_LAN
    #endif
    #define QUINLED_BUTTON1_GPIO 34
    #define QUINLED_BUTTON2_GPIO 35
    #define QUINLED_ETHERNET_CLK_IN_GPIO 0
    #ifndef QUINLED_ETHERNET_CRS_DV_GPIO
        #define QUINLED_ETHERNET_CRS_DV_GPIO 27
    #endif
    #define QUINLED_ETHERNET_MDC_GPIO 23
    #define QUINLED_ETHERNET_MDIO_GPIO 18
    #ifndef QUINLED_ETHERNET_RXD0_GPIO
        #define QUINLED_ETHERNET_RXD0_GPIO 25
    #endif
    #ifndef QUINLED_ETHERNET_RXD1_GPIO
        #define QUINLED_ETHERNET_RXD1_GPIO 26
    #endif
    #ifndef QUINLED_ETHERNET_TXD0_GPIO
        #define QUINLED_ETHERNET_TXD0_GPIO 19
    #endif
    #ifndef QUINLED_ETHERNET_TXD1_GPIO
        #define QUINLED_ETHERNET_TXD1_GPIO 22
    #endif
    #ifndef QUINLED_ETHERNET_TX_EN_GPIO
        #define QUINLED_ETHERNET_TX_EN_GPIO 21
    #endif
    #define QUINLED_HAS_AUDIO_INPUT 1
    #define QUINLED_HAS_ETHERNET 1
    #define QUINLED_I2C_SCL_GPIO 16
    #define QUINLED_I2C_SDA_GPIO 32
    #define QUINLED_I2S_SD_GPIO 39
    #define QUINLED_I2S_WS_GPIO 17
    #define QUINLED_LED_DATA1_GPIO 1
    #define QUINLED_LED_DATA2_GPIO 2
    #define QUINLED_LED_DATA3_GPIO 3
    #define QUINLED_LED_DATA4_GPIO 4
    #define QUINLED_LED_DATA5_GPIO 5
    #define QUINLED_LED_DATA6_GPIO 12
    #define QUINLED_LED_DATA7_GPIO 13
    #define QUINLED_LED_DATA8_GPIO 14
    #define QUINLED_LED_PORT_COUNT 8
    #define QUINLED_RELAY1_GPIO 33
    #define QUINLED_RELAY_COUNT 1
    #define QUINLED_SDCARD_CLK_GPIO 15
    #define QUINLED_SDCARD_CS_GPIO 17
    #define QUINLED_SDCARD_DI_GPIO 16
    #define QUINLED_SDCARD_DO_GPIO 36
#endif
