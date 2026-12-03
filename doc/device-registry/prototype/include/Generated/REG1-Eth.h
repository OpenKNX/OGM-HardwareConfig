#pragma once
// Generated from the device registry (devices/*.json). Do not edit.

#ifdef DEVICE_REG1_ETH
    #define DEVICE_HW_ID 0x1001
    #define DEVICE_ID "REG1-Eth"
    #define DEVICE_NAME "OpenKNX REG1 LAN Gateway"
    #define HW_INFO_TEXT "KNX-TP-Reiheneinbaugerät für die 35-mm-Hutschiene mit Erweiterung REG1-App-Eth (10/100Base-T Ethernet), komplett busversorgt, für die Verbindung von KNX und IP."
    #define HW_INFO_URL "https://device.openknx.de/REG1-Eth"
    #define KNX_SERIAL Serial1
    #define KNX_UART_NUM 0
    #define KNX_UART_RX_PIN 1
    #define KNX_UART_TX_PIN 0
    #define PROG_LED_PIN 25
    #define PROG_LED_PIN_ACTIVE_ON HIGH
    #define PROG_BUTTON_PIN 23
    #define SAVE_INTERRUPT_PIN 3
    #define INFO1_LED_PIN 6
    #define INFO1_LED_PIN_ACTIVE_ON HIGH
    #define INFO1_LED_LABEL "Info"
    #define INFO2_LED_PIN 24
    #define INFO2_LED_PIN_ACTIVE_ON HIGH
    #define INFO2_LED_LABEL "IP"
    #define INFO3_LED_PIN 22
    #define INFO3_LED_PIN_ACTIVE_ON HIGH
    #define INFO3_LED_LABEL "KNX"
    #define ETH_SPI_INTERFACE SPI1
    #define PIN_ETH_SCK 26
    #define PIN_ETH_MOSI 27
    #define PIN_ETH_MISO 28
    #define PIN_ETH_SS 29
    #define PIN_ETH_INT 17
    #define PIN_ETH_RES 18
    #define FUNC1_BUTTON_PIN 7
    #define OKNXHW_REG1_APP_ETH
    #define OKNXHW_REG1_CONTROLLER2040_V1
    #define OKNXHW_REG1_FRONT_AUTO
    #define OPENKNX_LEDCOLOR_CALIBRATION {50, 35, 63}
    #define OPENKNX_SERIALLED_ENABLE
    #define PIN_SD_SS REG1_APP_PIN7
    #define REG1_APP_PIN1 (29)
    #define REG1_APP_PIN2 (28)
    #define REG1_APP_PIN3 (27)
    #define REG1_APP_PIN4 (26)
    #define REG1_APP_PIN5 (18)
    #define REG1_APP_PIN6 (17)
    #define REG1_APP_PIN7 (16)
    #define REG1_FRONT_PIN1 (6)
    #define REG1_FRONT_PIN10 (23)
    #define REG1_FRONT_PIN3 (7)
    #define REG1_FRONT_PIN4 (24)
    #define REG1_FRONT_PIN7 (22)
    #define REG1_FRONT_PIN8 (25)
    #include "HardwareConfig/Code/REG1-Eth.h"
#endif
