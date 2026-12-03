#pragma once
// Generated from the device registry (devices/*.json). Do not edit.

#ifdef DEVICE_REG2_ESP_S3_PICO_V1
    #define DEVICE_HW_ID 0x1140
    #define DEVICE_ID "REG2-ESP-V1"
    #define DEVICE_NAME "OpenKNX REG2 ESP-Pico V1"
    #define HW_INFO_TEXT "OpenKNX REG2 mit ESP32-S3-Pico, KNX über TP, Klemmleiste mit 7 GPIOs, RGB-LED (WS2812), Ethernet-App-Board mit W5500 (SPI); noch nicht auf Hardware getestet."
    #define KNX_SERIAL Serial1
    #define KNX_UART_NUM 1
    #define KNX_UART_RX_PIN 12
    #define KNX_UART_TX_PIN 11
    #define PROG_LED_PIN 13
    #define PROG_LED_PIN_ACTIVE_ON HIGH
    #define PROG_BUTTON_PIN 4
    #define PROG_BUTTON_PIN_MODE INPUT_PULLUP
    #define OPENKNX_BUTTON_DEBOUNCE 0
    #define SAVE_INTERRUPT_PIN 5
    #define SDCARD_SPI_INTERFACE HSPI
    #define PIN_SDCARD_SCK 35
    #define PIN_SDCARD_MOSI 36
    #define PIN_SDCARD_MISO 37
    #define PIN_SDCARD_CS 38
    #define PIN_SDCARD_CD 39
    #define NEOPIX_LED_PIN 21
    #define NEOPIX_LED_COUNT 1
    #define NEOPIX_LED_TYPE NEO_GRB + NEO_KHZ800
    #define NEOPIX_LED_ORDER NEO_GRB
    #define NEOPIX_LED_ACTIVE_ON HIGH
    #define ETH_PHY_ADDR 1
    #define ETH_PHY_CS REG2_APP_PIN2
    #define ETH_PHY_IRQ REG2_APP_PIN5
    #define ETH_PHY_RST REG2_APP_PIN4
    #define ETH_PHY_SPI_HOST SPI2_HOST
    #define ETH_PHY_SPI_MISO REG2_APP_PIN1
    #define ETH_PHY_SPI_MOSI REG2_APP_PIN7
    #define ETH_PHY_SPI_SCK REG2_APP_PIN3
    #define ETH_PHY_TYPE ETH_PHY_W5500
    #define OKNXHW_REG2_ESPS3PICO_APP_ETH
    #define OKNXHW_REG2_ESPS3PICO_V1_COMMON
    #define OKNXHW_REG2_ESPS3PICO_V1_SAVE_INTERRUPT
    #define OKNXHW_REG2_ESP_USING_APP_BOARD
    #define PIN_ETH_RES ETH_PHY_RST
    #define PREFIX_ID "REG2-ESP-V1"
    #define PREFIX_NAME "OpenKNX REG2 ESP-Pico V1"
    #define REG2_APP_PIN1 42
    #define REG2_APP_PIN11 40
    #define REG2_APP_PIN12 39
    #define REG2_APP_PIN13 38
    #define REG2_APP_PIN14 37
    #define REG2_APP_PIN15 36
    #define REG2_APP_PIN16 35
    #define REG2_APP_PIN2 41
    #define REG2_APP_PIN3 1
    #define REG2_APP_PIN4 7
    #define REG2_APP_PIN5 8
    #define REG2_APP_PIN6 9
    #define REG2_APP_PIN7 2
    #define REG2_TERM_PIN10 6
    #define REG2_TERM_PIN4 15
    #define REG2_TERM_PIN5 16
    #define REG2_TERM_PIN6 17
    #define REG2_TERM_PIN7 18
    #define REG2_TERM_PIN8 33
    #define REG2_TERM_PIN9 34
    #include "HardwareConfig/Code/REG2-ESP-V1.h"
#endif
