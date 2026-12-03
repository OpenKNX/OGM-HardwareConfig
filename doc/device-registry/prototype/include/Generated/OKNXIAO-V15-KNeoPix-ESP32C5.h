#pragma once
// Generated from the device registry (devices/*.json). Do not edit.

#ifdef OKNXHW_OPENKNXIAO_KNEOPIX_ESP32C5_V15
    #define DEVICE_HW_ID 0x1342
    #define DEVICE_ID "OKNXIAO-V15-KNeoPix-ESP32C5"
    #define DEVICE_NAME "OpenKNXiao V1.5 KNeoPix ESP32C5"
    #define HW_INFO_TEXT "OpenKNX-Controller für adressierbare LED-Streifen auf Basis eines XIAO-Moduls: 8 LED-Ports mit Pegelwandler (SN74LV8T245), KNX über TP."
    #define HW_INFO_URL "https://go.openknx.de/kneopix"
    #define HW_LEVELSHIFTER HW_LEVELSHIFTER_SN74LV8T245
    #ifndef DEVICE_FLASH_SIZE_MB
        #define DEVICE_FLASH_SIZE_MB 8
    #endif
    #define KNX_SERIAL Serial1
    #define KNX_UART_NUM 0
    #define KNX_UART_RX_PIN 12
    #define KNX_UART_TX_PIN 11
    #ifndef PROG_LED_PIN
        #define PROG_LED_PIN 27
    #endif
    #ifndef PROG_LED_PIN_ACTIVE_ON
        #define PROG_LED_PIN_ACTIVE_ON LOW
    #endif
    #define PROG_BUTTON_PIN 1
    #define OPENKNX_BUTTON_DEBOUNCE 0
    #define HW_PORT_COUNT 8
    #define HW_PORT_1_GPIO 0
    #define HW_PORT_1_LABEL "D1"
    #define HW_PORT_2_GPIO 25
    #define HW_PORT_2_LABEL "D2"
    #define HW_PORT_3_GPIO 7
    #define HW_PORT_3_LABEL "D3"
    #define HW_PORT_4_GPIO 23
    #define HW_PORT_4_LABEL "D4"
    #define HW_PORT_5_GPIO 24
    #define HW_PORT_5_LABEL "D5"
    #define HW_PORT_6_GPIO 8
    #define HW_PORT_6_LABEL "D8"
    #define HW_PORT_7_GPIO 9
    #define HW_PORT_7_LABEL "D9"
    #define HW_PORT_8_GPIO 10
    #define HW_PORT_8_LABEL "D10"
    #define KNXIAO_TERM_PIN1 OKNXHW_OPENKNXIAO_D1
    #define KNXIAO_TERM_PIN2 OKNXHW_OPENKNXIAO_D2
    #define KNXIAO_TERM_PIN3 OKNXHW_OPENKNXIAO_D3
    #define KNXIAO_TERM_PIN6 OKNXHW_OPENKNXIAO_D8
    #define KNXIAO_TERM_PIN7 OKNXHW_OPENKNXIAO_D9
    #define KNXIAO_TERM_PIN8 OKNXHW_OPENKNXIAO_D10
    #define KNXIAO_TERM_PIN_NEOPIN1 OKNXHW_OPENKNXIAO_D4
    #define KNXIAO_TERM_PIN_NEOPIN2 OKNXHW_OPENKNXIAO_D5
    #define OKNXHW_OPENKNXIAO_D0 1
    #define OKNXHW_OPENKNXIAO_D1 0
    #define OKNXHW_OPENKNXIAO_D10 10
    #define OKNXHW_OPENKNXIAO_D2 25
    #define OKNXHW_OPENKNXIAO_D3 7
    #define OKNXHW_OPENKNXIAO_D4 23
    #define OKNXHW_OPENKNXIAO_D5 24
    #define OKNXHW_OPENKNXIAO_D6 11
    #define OKNXHW_OPENKNXIAO_D7 12
    #define OKNXHW_OPENKNXIAO_D8 8
    #define OKNXHW_OPENKNXIAO_D9 9
    #define OKNXHW_OPENKNXIAO_ESP32C5
    #define OKNXHW_OPENKNXIAO_LED_1_BLUE -1
    #define OKNXHW_OPENKNXIAO_LED_1_GREEN -1
    #define OKNXHW_OPENKNXIAO_LED_1_RED -1
    #define OKNXHW_OPENKNXIAO_LED_1_YELLOW 27
    #define OKNXHW_OPENKNXIAO_NEOPIXEL -1
    #define OKNXHW_OPENKNXIAO_NEOPIXEL_PWR -1
    #define OKNXHW_OPENKNXIAO_NO_USER_LED -1
    #define OKNXHW_OPENKNXIAO_V1_COMMON
    #define OKNXHW_OPENKNXIAO_V1_TERMINAL
    #define OKNXHW_OPENKNXIAO_V1_TERMINAL_NEOPIX
    #define PREFIX_ID "OKNXIAO-"
    #define PREFIX_NAME "OpenKNXiao "
#endif
