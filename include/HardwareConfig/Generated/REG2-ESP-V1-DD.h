#pragma once
// Generated from the device registry (devices/*.json). Do not edit.

#ifdef DEVICE_REG2_ESP_S3_PICO_V1_DD
    #define DEVICE_HW_ID 0x1141
    #define DEVICE_ID "REG2-ESP-V1-DD"
    #define DEVICE_NAME "OpenKNX REG2 ESP-Pico V1 DeviceDisplay"
    #define HW_INFO_TEXT "OpenKNX REG2 mit ESP32-S3-Pico, KNX über TP, Klemmleiste mit 7 GPIOs, RGB-LED (WS2812), Ethernet-App-Board mit W5500 (SPI), Gerätedisplay 128×64 (I2C) mit Navigationstasten und zwei Front-LEDs; noch nicht auf Hardware getestet."
    #define KNX_SERIAL Serial1
    #define KNX_UART_NUM 1
    #define KNX_UART_RX_PIN 12
    #define KNX_UART_TX_PIN 11
    #define PROG_BUTTON_PIN 4
    #define PROG_BUTTON_PIN_MODE INPUT_PULLUP
    #define OPENKNX_BUTTON_DEBOUNCE 0
    #define SAVE_INTERRUPT_PIN 5
    #define OPENKNX_SERIALLED_COLOR_BLUE 0, 0, 63
    #define OPENKNX_SERIALLED_COLOR_GREEN 0, 35, 0
    #define OPENKNX_SERIALLED_COLOR_RED 50, 0, 0
    #define OPENKNX_SERIALLED_COLOR_YELLOW 40, 30, 0
    #ifndef ARDUINO_ARCH_ESP32
        #define OKNXHW_DEVICE_DISPLAY_I2C_INST i2c1
    #else
        #define OKNXHW_DEVICE_DISPLAY_I2C_INST openknxScheduledWire
    #endif
    #define OKNXHW_DEVICE_DISPLAY_I2C_SDA 6
    #define OKNXHW_DEVICE_DISPLAY_I2C_SCL 40
    #define OKNXHW_DEVICE_DISPLAY_I2C_ADDRESS 0x3C
    #define OKNXHW_DEVICE_DISPLAY_WIDTH 128
    #define OKNXHW_DEVICE_DISPLAY_HEIGHT 64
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
    #define OPENKNX_SERIALLED_ENABLE
    #define OPENKNX_SERIALLED_PIN 21
    #define OPENKNX_SERIALLED_NUM 1
    #define OPENKNX_LEDEFFECT_PULSE_MIN 50
    #define OPENKNX_GPIO_NUM 1
    #define OPENKNX_GPIO_TYPES OPENKNX_GPIO_T_PCA9557
    #define OPENKNX_GPIO_ADDRS 0x18
    #define OPENKNX_GPIO_INTS 0xFF
    #ifndef ARDUINO_ARCH_ESP32
        #define OPENKNX_GPIO_WIRE i2c1
    #else
        #define OPENKNX_GPIO_WIRE openknxScheduledWire
    #endif
    #define OPENKNX_GPIO_CLOCK 400000
    #define OPENKNX_GPIO_SDA 6
    #define OPENKNX_GPIO_SCL 40
    #define ETH_PHY_ADDR 1
    #define ETH_PHY_CS REG2_APP_PIN2
    #define ETH_PHY_IRQ REG2_APP_PIN5
    #define ETH_PHY_RST REG2_APP_PIN4
    #define ETH_PHY_SPI_HOST SPI2_HOST
    #define ETH_PHY_SPI_MISO REG2_APP_PIN1
    #define ETH_PHY_SPI_MOSI REG2_APP_PIN7
    #define ETH_PHY_SPI_SCK REG2_APP_PIN3
    #define ETH_PHY_TYPE ETH_PHY_W5500
    #define FRONT_CTRL_DOWN 0x104
    #define FRONT_CTRL_LED1_R 0x101
    #define FRONT_CTRL_LED2_G 0x102
    #define FRONT_CTRL_LEFT 0x100
    #define FRONT_CTRL_LEFT2 0x103
    #define FRONT_CTRL_OK 0x106
    #define FRONT_CTRL_RIGHT 0x105
    #define FRONT_CTRL_UP 0x107
    #define INFO1_LED_LABEL "rot, links"
    #define INFO2_LED_LABEL "grün, rechts"
    #define INFO3_LED_LABEL "RGB"
    #define OKNHW_HAS_SERIALLED_COLOR
    #define OKNXHW_REG2_DEVICE_DISPLAY_HEIGHT 64
    #define OKNXHW_REG2_DEVICE_DISPLAY_WIDTH 128
    #define OKNXHW_REG2_ESPS3PICO_APP_ETH
    #define OKNXHW_REG2_ESPS3PICO_V1_COMMON
    #define OKNXHW_REG2_ESPS3PICO_V1_SAVE_INTERRUPT
    #define OKNXHW_REG2_ESP_DEVICE_DISPLAY
    #define OKNXHW_REG2_ESP_USING_APP_BOARD
    #define OKNXHW_REG2_HWDISPLAY_I2C_ADDRESS 0x3C
    #ifndef ARDUINO_ARCH_ESP32
        #define OKNXHW_REG2_HWDISPLAY_I2C_INST i2c1
    #else
        #define OKNXHW_REG2_HWDISPLAY_I2C_INST openknxScheduledWire
    #endif
    #define OKNXHW_REG2_HWDISPLAY_I2C_SCL REG2_APP_PIN11
    #define OKNXHW_REG2_HWDISPLAY_I2C_SDA REG2_TERM_PIN10
    #define OKNXHW_REG2_HWRTCLOCK_I2C_ADDRESS 0x68
    #define OPENKNX_PCA9557_PINS FRONT_CTRL_LEFT, FRONT_CTRL_LED1_R, FRONT_CTRL_LED2_G, FRONT_CTRL_LEFT2, FRONT_CTRL_DOWN, FRONT_CTRL_RIGHT, FRONT_CTRL_OK, FRONT_CTRL_UP
    #define OPENKNX_PCA9557_PINS_COUNT 8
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
    #ifdef ARDUINO_ARCH_ESP32
        #define OPENKNX_I2C_SCHEDULER
    #endif
    #include "HardwareConfig/Code/REG2-ESP-V1-DD.h"
#endif
