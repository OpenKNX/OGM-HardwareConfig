#pragma once
// Generated from the device registry (devices/*.json). Do not edit.

#ifdef OKNXHW_OPENKNXIAO_KNEOPIX_ESP32C3_V15
    #define DEVICE_HW_ID 0x1352
    #define DEVICE_ID "OKNXIAO-V15-KNeoPix-ESP32C3"
    #define DEVICE_NAME "OpenKNXiao V1.5 KNeoPix ESP32C3"
    #define HW_INFO_TEXT "OpenKNX-Controller für adressierbare LED-Streifen auf Basis eines XIAO-Moduls: 8 LED-Ports mit Pegelwandler (SN74LV8T245), KNX über TP."
    #define HW_INFO_URL "https://go.openknx.de/kneopix"
    #define HW_LEVELSHIFTER HW_LEVELSHIFTER_SN74LV8T245
    #ifndef DEVICE_FLASH_SIZE_MB
        #define DEVICE_FLASH_SIZE_MB 4
    #endif
    #define KNX_SERIAL Serial1
    #define KNX_UART_NUM 0
    #define KNX_UART_RX_PIN 20
    #define KNX_UART_TX_PIN 21
    #ifndef PROG_LED_PIN
        #define PROG_LED_PIN (-1)
    #endif
    #ifndef PROG_LED_PIN_ACTIVE_ON
        #define PROG_LED_PIN_ACTIVE_ON HIGH
    #endif
    #define PROG_BUTTON_PIN 2
    #define OPENKNX_BUTTON_DEBOUNCE 0
    #define HW_PORT_COUNT 8
    #define HW_PORT_1_GPIO 3
    #define HW_PORT_1_LABEL "D1"
    #define HW_PORT_2_GPIO 4
    #define HW_PORT_2_LABEL "D2"
    #define HW_PORT_3_GPIO 5
    #define HW_PORT_3_LABEL "D3"
    #define HW_PORT_4_GPIO 6
    #define HW_PORT_4_LABEL "D4"
    #define HW_PORT_5_GPIO 7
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
    #define OKNXHW_OPENKNXIAO_D0 2
    #define OKNXHW_OPENKNXIAO_D1 3
    #define OKNXHW_OPENKNXIAO_D10 10
    #define OKNXHW_OPENKNXIAO_D2 4
    #define OKNXHW_OPENKNXIAO_D3 5
    #define OKNXHW_OPENKNXIAO_D4 6
    #define OKNXHW_OPENKNXIAO_D5 7
    #define OKNXHW_OPENKNXIAO_D6 21
    #define OKNXHW_OPENKNXIAO_D7 20
    #define OKNXHW_OPENKNXIAO_D8 8
    #define OKNXHW_OPENKNXIAO_D9 9
    #define OKNXHW_OPENKNXIAO_ESP32C3
    #define OKNXHW_OPENKNXIAO_LED_1_BLUE -1
    #define OKNXHW_OPENKNXIAO_LED_1_GREEN -1
    #define OKNXHW_OPENKNXIAO_LED_1_RED -1
    #define OKNXHW_OPENKNXIAO_LED_1_YELLOW -1
    #define OKNXHW_OPENKNXIAO_NEOPIXEL -1
    #define OKNXHW_OPENKNXIAO_NEOPIXEL_PWR -1
    #define OKNXHW_OPENKNXIAO_NO_USER_LED -1
    #define OKNXHW_OPENKNXIAO_V1_COMMON
    #define OKNXHW_OPENKNXIAO_V1_TERMINAL
    #define OKNXHW_OPENKNXIAO_V1_TERMINAL_NEOPIX
    #define PREFIX_ID "OKNXIAO-"
    #define PREFIX_NAME "OpenKNXiao "
#endif
