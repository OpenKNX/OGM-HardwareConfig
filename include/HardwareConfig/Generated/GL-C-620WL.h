#pragma once
// Generated from the device registry (devices/*.json). Do not edit.

#ifdef DEVICE_GL_C_620WL
    #define DEVICE_HW_ID 0x2002
    #define DEVICE_ID "GL-C-620WL"
    #define DEVICE_NAME "Gledopto GL-C-620WL ESP32"
    #define DEVICE_THIRD_PARTY
    #define HW_INFO_LOGO "HardwareConfig/Others/Gledopto/logo.png"
    #ifndef SERIAL_DEBUG
        #define SERIAL_DEBUG Serial
    #endif
    #ifndef KNX_SERIAL
        #define KNX_SERIAL Serial1
    #endif
    #ifndef KNX_UART_NUM
        #define KNX_UART_NUM 1
    #endif
    #ifndef KNX_UART_RX_PIN
        #define KNX_UART_RX_PIN 36
    #endif
    #ifndef KNX_UART_TX_PIN
        #define KNX_UART_TX_PIN 3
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
        #define PROG_BUTTON_PIN 13
    #endif
    #ifndef ETH_PHY_TYPE
        #define ETH_PHY_TYPE ETH_PHY_LAN8720
    #endif
    #ifndef ETH_PHY_ADDR
        #define ETH_PHY_ADDR 1
    #endif
    #ifndef ETH_PHY_MDC
        #define ETH_PHY_MDC 23
    #endif
    #ifndef ETH_PHY_MDIO
        #define ETH_PHY_MDIO 33
    #endif
    #ifndef ETH_PHY_POWER
        #define ETH_PHY_POWER 5
    #endif
    #ifndef ETH_CLK_MODE
        #define ETH_CLK_MODE ETH_CLOCK_GPIO0_IN
    #endif
    #define HW_PORT_COUNT 3
    #define HW_PORT_1_GPIO 16
    #define HW_PORT_1_LABEL "IO16 (LED 1)"
    #define HW_PORT_2_GPIO 2
    #define HW_PORT_2_LABEL "IO2 (LED 2)"
    #define HW_PORT_3_GPIO 18
    #define HW_PORT_3_LABEL "IO18 (Relais)"
    #define HW_RELAY_COUNT 1
    #define HW_RELAY_1_GPIO 18
    #define HW_RELAY_1_LABEL "IO18 (Relais)"
    #define GLEDOPTO_BUTTON_GPIO 13
    #define GLEDOPTO_ETHERNET_CLK_IN_GPIO 0
    #define GLEDOPTO_ETHERNET_CLK_MODE ETH_CLOCK_GPIO0_IN
    #define GLEDOPTO_ETHERNET_CRS_DV_GPIO 27
    #define GLEDOPTO_ETHERNET_MDC_GPIO 23
    #define GLEDOPTO_ETHERNET_MDIO_GPIO 33
    #define GLEDOPTO_ETHERNET_POWER_GPIO 5
    #define GLEDOPTO_ETHERNET_RXD0_GPIO 25
    #define GLEDOPTO_ETHERNET_RXD1_GPIO 26
    #define GLEDOPTO_ETHERNET_TXD0_GPIO 19
    #define GLEDOPTO_ETHERNET_TXD1_GPIO 22
    #define GLEDOPTO_ETHERNET_TXEN_GPIO 21
    #define GLEDOPTO_LED_DATA1_GPIO 16
    #define GLEDOPTO_LED_DATA2_GPIO 2
    #define GLEDOPTO_RELAIS1_GPIO 18
#endif
