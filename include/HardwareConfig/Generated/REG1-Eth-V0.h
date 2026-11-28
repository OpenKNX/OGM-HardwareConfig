#pragma once
// Generated from the device registry (devices/*.json). Do not edit.

#ifdef DEVICE_REG1_ETH_V0
    #define DEVICE_HW_ID 0x1000
    #define DEVICE_ID "REG1-Eth-V0"
    #define DEVICE_NAME "OpenKNX REG1 LAN Gateway V0"
    #define HW_INFO_TEXT "Frühe Version des REG1 LAN Gateway (Controller2040 V00.01–V00.89): KNX-TP-Reiheneinbaugerät für die 35-mm-Hutschiene mit Erweiterung REG1-App-Eth (Ethernet über SPI)."
    #define KNX_SERIAL Serial1
    #define KNX_UART_NUM 0
    #define KNX_UART_RX_PIN 1
    #define KNX_UART_TX_PIN 0
    #define PROG_LED_PIN 2
    #define PROG_LED_PIN_ACTIVE_ON HIGH
    #define PROG_BUTTON_PIN 7
    #define SAVE_INTERRUPT_PIN 6
    #define ETH_SPI_INTERFACE SPI1
    #define PIN_ETH_SCK 26
    #define PIN_ETH_MOSI 27
    #define PIN_ETH_MISO 28
    #define PIN_ETH_SS 29
    #define PIN_ETH_INT 17
    #define PIN_ETH_RES 18
    #define INFO_LED_PIN (3)
    #define INFO_LED_PIN_ACTIVE_ON HIGH
    #define OKNXHW_REG1_APP_ETH
    #define OKNXHW_REG1_CONTROLLER2040
    #define PIN_SD_SS REG1_APP_PIN7
    #define REG1_APP_PIN1 (29)
    #define REG1_APP_PIN2 (28)
    #define REG1_APP_PIN3 (27)
    #define REG1_APP_PIN4 (26)
    #define REG1_APP_PIN5 (18)
    #define REG1_APP_PIN6 (17)
    #define REG1_APP_PIN7 (16)
#endif
