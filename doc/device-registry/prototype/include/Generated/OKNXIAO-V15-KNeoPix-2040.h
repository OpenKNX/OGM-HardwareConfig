#pragma once
// Generated from the device registry (devices/*.json). Do not edit.

#ifdef OKNXHW_OPENKNXIAO_KNEOPIX_RP2040_V15
    #define DEVICE_HW_ID 0x1302
    #define DEVICE_ID "OKNXIAO-V15-KNeoPix-2040"
    #define DEVICE_NAME "OpenKNXiao V1.5 KNeoPix RP2040"
    #define HW_INFO_TEXT "OpenKNX-Controller für adressierbare LED-Streifen auf Basis eines XIAO-Moduls: 8 LED-Ports mit Pegelwandler (SN74LV8T245), KNX über TP."
    #define HW_INFO_URL "https://go.openknx.de/kneopix"
    #define HW_LEVELSHIFTER HW_LEVELSHIFTER_SN74LV8T245
    #ifndef DEVICE_FLASH_SIZE_MB
        #define DEVICE_FLASH_SIZE_MB 2
    #endif
    #define KNX_SERIAL Serial1
    #define KNX_UART_NUM 0
    #define KNX_UART_RX_PIN 1
    #define KNX_UART_TX_PIN 0
    #ifndef PROG_LED_PIN
        #define PROG_LED_PIN 17
    #endif
    #ifndef PROG_LED_PIN_ACTIVE_ON
        #define PROG_LED_PIN_ACTIVE_ON LOW
    #endif
    #define PROG_BUTTON_PIN 26
    #define OPENKNX_BUTTON_DEBOUNCE 0
    #define OPENKNX_SERIALLED_COLOR_BLUE 0, 0, 63
    #define OPENKNX_SERIALLED_COLOR_GREEN 0, 35, 0
    #define OPENKNX_SERIALLED_COLOR_RED 50, 0, 0
    #define OPENKNX_SERIALLED_COLOR_YELLOW 40, 30, 0
    #define INFO1_LED_PIN 16
    #define INFO1_LED_PIN_ACTIVE_ON LOW
    #define INFO1_LED_LABEL "grün"
    #define INFO2_LED_PIN 25
    #define INFO2_LED_PIN_ACTIVE_ON LOW
    #define INFO2_LED_LABEL "blau"
    #define NEOPIX_LED_PIN 12
    #define NEOPIX_LED_POWER_PIN 11
    #define NEOPIX_LED_COUNT 1
    #define NEOPIX_LED_TYPE NEO_GRB
    #define NEOPIX_LED_ORDER NEO_GRB
    #define NEOPIX_LED_ACTIVE_ON HIGH
    #define NEOPIX_LED_SPEED 800000
    #define HW_PORT_COUNT 8
    #define HW_PORT_1_GPIO 27
    #define HW_PORT_1_LABEL "D1"
    #define HW_PORT_2_GPIO 28
    #define HW_PORT_2_LABEL "D2"
    #define HW_PORT_3_GPIO 29
    #define HW_PORT_3_LABEL "D3"
    #define HW_PORT_4_GPIO 6
    #define HW_PORT_4_LABEL "D4"
    #define HW_PORT_5_GPIO 7
    #define HW_PORT_5_LABEL "D5"
    #define HW_PORT_6_GPIO 2
    #define HW_PORT_6_LABEL "D8"
    #define HW_PORT_7_GPIO 4
    #define HW_PORT_7_LABEL "D9"
    #define HW_PORT_8_GPIO 3
    #define HW_PORT_8_LABEL "D10"
    #define KNXIAO_TERM_PIN1 OKNXHW_OPENKNXIAO_D1
    #define KNXIAO_TERM_PIN2 OKNXHW_OPENKNXIAO_D2
    #define KNXIAO_TERM_PIN3 OKNXHW_OPENKNXIAO_D3
    #define KNXIAO_TERM_PIN6 OKNXHW_OPENKNXIAO_D8
    #define KNXIAO_TERM_PIN7 OKNXHW_OPENKNXIAO_D9
    #define KNXIAO_TERM_PIN8 OKNXHW_OPENKNXIAO_D10
    #define KNXIAO_TERM_PIN_NEOPIN1 OKNXHW_OPENKNXIAO_D4
    #define KNXIAO_TERM_PIN_NEOPIN2 OKNXHW_OPENKNXIAO_D5
    #define OKNXHW_OPENKNXIAO_D0 26
    #define OKNXHW_OPENKNXIAO_D1 27
    #define OKNXHW_OPENKNXIAO_D10 3
    #define OKNXHW_OPENKNXIAO_D2 28
    #define OKNXHW_OPENKNXIAO_D3 29
    #define OKNXHW_OPENKNXIAO_D4 6
    #define OKNXHW_OPENKNXIAO_D5 7
    #define OKNXHW_OPENKNXIAO_D6 0
    #define OKNXHW_OPENKNXIAO_D7 1
    #define OKNXHW_OPENKNXIAO_D8 2
    #define OKNXHW_OPENKNXIAO_D9 4
    #define OKNXHW_OPENKNXIAO_LED_1_BLUE 25
    #define OKNXHW_OPENKNXIAO_LED_1_GREEN 16
    #define OKNXHW_OPENKNXIAO_LED_1_RED 17
    #define OKNXHW_OPENKNXIAO_NEOPIXEL 12
    #define OKNXHW_OPENKNXIAO_NEOPIXEL_PWR 11
    #define OKNXHW_OPENKNXIAO_RP2040
    #define OKNXHW_OPENKNXIAO_RP2040_V1_LED1
    #define OKNXHW_OPENKNXIAO_RP2040_V1_LED2
    #define OKNXHW_OPENKNXIAO_V1_COMMON
    #define OKNXHW_OPENKNXIAO_V1_NEOPIXEL
    #define OKNXHW_OPENKNXIAO_V1_TERMINAL
    #define OKNXHW_OPENKNXIAO_V1_TERMINAL_NEOPIX
    #define PREFIX_ID "OKNXIAO-"
    #define PREFIX_NAME "OpenKNXiao "
#endif
