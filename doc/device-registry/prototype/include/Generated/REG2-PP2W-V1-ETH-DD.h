#pragma once
// Generated from the device registry (devices/*.json). Do not edit.

#ifdef DEVICE_REG2_PIPICO2_W_V1_ETH_DD
    #define DEVICE_HW_ID 0x1135
    #define DEVICE_ID "REG2-PP2W-V1-ETH-DD"
    #define DEVICE_NAME "OpenKNX REG2 PiPico2 W V1 Ethernet Display"
    #define HW_INFO_TEXT "OpenKNX REG2 mit Raspberry Pi Pico 2 W (RP2350), KNX über TP oder IP über WLAN (je nach Firmware), Klemmleiste mit 7 GPIOs, Gerätedisplay 128×64 (I2C) mit Navigationstasten und zwei Front-LEDs, Ethernet-App-Board (SPI) mit SD-Kartenslot."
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
    #define INFO1_LED_PIN 0x101
    #define INFO1_LED_PIN_ACTIVE_ON HIGH
    #define INFO1_LED_LABEL "rot, links"
    #define INFO2_LED_PIN 0x102
    #define INFO2_LED_PIN_ACTIVE_ON HIGH
    #define INFO2_LED_LABEL "grün, rechts"
    #define OPENKNX_WIFI_LED_PIN LED_BUILTIN
    #define OPENKNX_I2C_SCHEDULER
    #define OKNXHW_DEVICE_DISPLAY_I2C_INST openknxScheduledWire
    #define OKNXHW_DEVICE_DISPLAY_I2C_SDA 22
    #define OKNXHW_DEVICE_DISPLAY_I2C_SCL 15
    #define OKNXHW_DEVICE_DISPLAY_I2C_ADDRESS 0x3C
    #define OKNXHW_DEVICE_DISPLAY_WIDTH 128
    #define OKNXHW_DEVICE_DISPLAY_HEIGHT 64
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
    #define OPENKNX_GPIO_NUM 1
    #define OPENKNX_GPIO_TYPES OPENKNX_GPIO_T_PCA9557
    #define OPENKNX_GPIO_ADDRS 0x18
    #define OPENKNX_GPIO_INTS 0xFF
    #define OPENKNX_GPIO_WIRE openknxScheduledWire
    #define OPENKNX_GPIO_CLOCK 400000
    #define OPENKNX_GPIO_SDA 22
    #define OPENKNX_GPIO_SCL 15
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
    #define OKNXHW_REG2_PIPICO_W_V1_WIFI_LED
    #define PREFIX_ID "REG2-PP2W-V1"
    #define PREFIX_NAME "OpenKNX REG2 PiPico2 W V1"
    #define FRONT_CTRL_DOWN 0x104
    #define FRONT_CTRL_LED1_R 0x101
    #define FRONT_CTRL_LED2_G 0x102
    #define FRONT_CTRL_LEFT 0x100
    #define FRONT_CTRL_LEFT2 0x103
    #define FRONT_CTRL_OK 0x106
    #define FRONT_CTRL_RIGHT 0x105
    #define FRONT_CTRL_UP 0x107
    #define OKNXHW_REG2_DD_FRONT_LEDS
    #define OKNXHW_REG2_DEVICE_DISPLAY
    #define OKNXHW_REG2_DEVICE_DISPLAY_HEIGHT 64
    #define OKNXHW_REG2_DEVICE_DISPLAY_WIDTH 128
    #define OKNXHW_REG2_HWDISPLAY_I2C_ADDRESS 0x3C
    #define OKNXHW_REG2_HWDISPLAY_I2C_INST openknxScheduledWire
    #define OKNXHW_REG2_HWDISPLAY_I2C_SCL 15
    #define OKNXHW_REG2_HWDISPLAY_I2C_SDA 22
    #define OKNXHW_REG2_HWRTCLOCK_I2C_ADDRESS 0x68
    #define OPENKNX_PCA9557_PINS FRONT_CTRL_LEFT, FRONT_CTRL_LED1_R, FRONT_CTRL_LED2_G, FRONT_CTRL_LEFT2, FRONT_CTRL_DOWN, FRONT_CTRL_RIGHT, FRONT_CTRL_OK, FRONT_CTRL_UP
    #define OPENKNX_PCA9557_PINS_COUNT 8
    #define OKNXHW_REG2_PIPICO_APP_ETH
    #define OKNXHW_REG2_USING_APP_BOARD
#endif
