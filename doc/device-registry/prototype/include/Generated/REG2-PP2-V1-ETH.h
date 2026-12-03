#pragma once
// Generated from the device registry (devices/*.json). Do not edit.

#ifdef DEVICE_REG2_PIPICO2_V1_ETH
    #define DEVICE_HW_ID 0x1124
    #define DEVICE_ID "REG2-PP2-V1-ETH"
    #define DEVICE_NAME "OpenKNX REG2 PiPico2 V1 Ethernet"
    #define HW_INFO_TEXT "OpenKNX REG2 mit Raspberry Pi Pico 2 (RP2350), KNX über TP, Klemmleiste mit 7 GPIOs, Ethernet-App-Board (SPI) mit SD-Kartenslot."
    #define KNX_SERIAL Serial1
    #define KNX_UART_NUM 0
    #define KNX_UART_RX_PIN 1
    #define KNX_UART_TX_PIN 0
    #define PROG_LED_PIN 2
    #define PROG_LED_PIN_ACTIVE_ON HIGH
    #define PROG_BUTTON_PIN 20
    #define PROG_BUTTON_PIN_MODE INPUT_PULLUP
    #define OPENKNX_BUTTON_DEBOUNCE 0
    #define SAVE_INTERRUPT_PIN 21
    #define INFO1_LED_PIN 25
    #define INFO1_LED_PIN_ACTIVE_ON HIGH
    #define INFO1_LED_LABEL "Pico-LED"
    #define ETH_SPI_INTERFACE SPI
    #define PIN_ETH_SCK 18
    #define PIN_ETH_MOSI 19
    #define PIN_ETH_MISO 16
    #define PIN_ETH_SS 17
    #define PIN_ETH_INT 27
    #define PIN_ETH_RES 26
    #define SDCARD_SPI_INTERFACE SPI1
    #define PIN_SDCARD_SCK 10
    #define PIN_SDCARD_MOSI 11
    #define PIN_SDCARD_MISO 12
    #define PIN_SDCARD_CS 13
    #define PIN_SDCARD_CD 14
    #define OKNXHW_REG2_PIPICO_V1_COMMON
    #define REG2_APP_PIN1 16
    #define REG2_APP_PIN11 15
    #define REG2_APP_PIN12 14
    #define REG2_APP_PIN13 13
    #define REG2_APP_PIN14 12
    #define REG2_APP_PIN15 11
    #define REG2_APP_PIN16 10
    #define REG2_APP_PIN2 17
    #define REG2_APP_PIN3 18
    #define REG2_APP_PIN4 26
    #define REG2_APP_PIN5 27
    #define REG2_APP_PIN6 28
    #define REG2_APP_PIN7 19
    #define REG2_TERM_PIN10 22
    #define REG2_TERM_PIN4 4
    #define REG2_TERM_PIN5 5
    #define REG2_TERM_PIN6 6
    #define REG2_TERM_PIN7 7
    #define REG2_TERM_PIN8 8
    #define REG2_TERM_PIN9 9
    #define OKNXHW_REG2_PIPICO_V1_SAVE_INTERRUPT
    #define OKNXHW_REG2_PIPICO_V1_LED1
    #define PREFIX_ID "REG2-PP2-V1"
    #define PREFIX_NAME "OpenKNX REG2 PiPico2 V1"
    #define OKNXHW_REG2_PIPICO_APP_ETH
    #define OKNXHW_REG2_USING_APP_BOARD
#endif
