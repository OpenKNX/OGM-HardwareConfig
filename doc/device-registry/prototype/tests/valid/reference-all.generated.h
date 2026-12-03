#pragma once
// Generated from the device registry (devices/*.json). Do not edit.

#ifdef DEVICE_REFERENCE_ALL
    #define DEVICE_HW_ID 0xF000
    #define DEVICE_ID "REFERENCE-All"
    #define DEVICE_NAME "OpenKNX Reference All Fields"
    #define HARDWARE_NAME "REFERENCE-ALL V00.01"
    #define HW_INFO_TEXT "Referenzgerät für das Schema der Geräte-Registry: alle Felder und Komponententypen, keine reale Hardware."
    #define HW_INFO_TEXT2 "Zweiter Teil der Gerätekarte, direkt darunter."
    #define HW_INFO_URL "https://example.org/reference"
    #define HW_INFO_LOGO "HardwareConfig/OpenKNX/logo.png"
    #define HW_LEVELSHIFTER HW_LEVELSHIFTER_SN74LV8T245
    #ifndef DEVICE_FLASH_SIZE_MB
        #define DEVICE_FLASH_SIZE_MB 4
    #endif
    #define DEVICE_PSRAM_SIZE_MB 8
    #ifndef SERIAL_DEBUG
        #define SERIAL_DEBUG Serial
    #endif
    #define REFHW_P1 14
    #define REFHW_P2 15
    #define REFHW_P3 16
    #define REFHW_P4 17
    #define KNX_SERIAL Serial1
    #define KNX_UART_NUM 0
    #define KNX_UART_RX_PIN 1
    #define KNX_UART_TX_PIN 0
    #if !defined(KNX_IP_LAN) && !defined(KNX_IP_WIFI)
        #define KNX_IP_WIFI
    #endif
    #define PROG_LED_PIN 0
    #define PROG_LED_COLOR OpenKNX::Led::Color::Red
    #ifndef PROG_BUTTON_PIN
        #define PROG_BUTTON_PIN 2
    #endif
    #define PROG_BUTTON_PIN_MODE INPUT_PULLUP
    #define PROG_BUTTON_PIN_INTERRUPT_ON FALLING
    #define OPENKNX_BUTTON_DEBOUNCE 0
    #define SAVE_INTERRUPT_PIN 3
    #define SAVE_POWER_PIN 7
    #define SAVE_POWER_PIN_POWER_OFF LOW
    #define SAVE_POWER_PIN_POWER_ON HIGH
    #define OPENKNX_SERIALLED_COLOR_GREEN 0, 35, 0
    #define OPENKNX_SERIALLED_COLOR_YELLOW 40, 30, 0
    #define INFO1_LED_PIN 8
    #define INFO1_LED_PIN_ACTIVE_ON HIGH
    #define INFO2_LED_PIN 1
    #define INFO2_LED_COLOR OPENKNX_SERIALLED_COLOR_GREEN
    #define INFO2_LED_LABEL "grün"
    #define OPENKNX_INFOLED2_DEFAULT 3
    #define INFO2_LED_BRIGHTNESS 40
    #define INFO3_LED_PIN 0x103
    #define INFO3_LED_PIN_ACTIVE_ON HIGH
    #define INFO3_LED_LABEL "Front"
    #define OPENKNX_SERIALLED_ENABLE
    #define OPENKNX_SERIALLED_PIN 9
    #define OPENKNX_SERIALLED_NUM 4
    #define OPENKNX_SERIALLED_POWER_PIN 10
    #define OPENKNX_LEDCOLOR_CALIBRATION {50, 35, 63}
    #define OPENKNX_LEDEFFECT_PULSE_MIN 50
    #define NEOPIX_LED_PIN 11
    #define NEOPIX_LED_POWER_PIN 12
    #define NEOPIX_LED_COUNT 1
    #define NEOPIX_LED_TYPE NEO_GRB
    #define NEOPIX_LED_ORDER NEO_GRB
    #define NEOPIX_LED_ACTIVE_ON HIGH
    #define NEOPIX_LED_SPEED 800000
    #define OPENKNX_WIFI_LED_PIN LED_BUILTIN
    #define FUNC1_BUTTON_PIN 19
    #define REFHW_BUTTON2_PIN 20
    #define OPENKNX_BI_GPIO_COUNT 2
    #define OPENKNX_BI_GPIO_PINS 21, 22
    #define OPENKNX_BI_ONLEVEL LOW
    #define OPENKNX_BI_PULSE 23
    #define REFHW_BI1_PIN 21
    #define OPENKNX_I2C_SCHEDULER
    #define OKNXHW_DEVICE_DISPLAY_I2C_INST openknxScheduledWire
    #define OKNXHW_DEVICE_DISPLAY_I2C_SDA 24
    #define OKNXHW_DEVICE_DISPLAY_I2C_SCL 25
    #define OKNXHW_DEVICE_DISPLAY_I2C_ADDRESS 0x3C
    #define OKNXHW_DEVICE_DISPLAY_WIDTH 128
    #define OKNXHW_DEVICE_DISPLAY_HEIGHT 64
    #define OKNXHW_DEVICE_RTC_I2C_ADDRESS 0x68
    #define OKNXHW_DEVICE_RTC_EEPROM_I2C_ADDRESS 0x57
    #define OKNXHW_DEVICE_RTC_I2C_SDA 24
    #define OKNXHW_DEVICE_RTC_I2C_SCL 25
    #define OKNXHW_DEVICE_RTC_I2C_INST i2c1
    #define REFHW_RTC_EEPROM_ADDRESS 0x57
    #define REFHW_RTC_SDA 24
    #define REFHW_FRONT_LEFT 0x100
    #define REFHW_FRONT_LED_R 0x101
    #define REFHW_FRONT_LED_G 0x102
    #define REFHW_FRONT_LED3 0x103
    #define OPENKNX_PCA9557_PINS_COUNT 4
    #define OPENKNX_PCA9557_PINS REFHW_FRONT_LEFT, REFHW_FRONT_LED_R, REFHW_FRONT_LED_G, REFHW_FRONT_LED3
    #define REFHW_TCA_ADDR 0x20
    #define REFHW_TCA_CHIP TCA6408
    #define HW_POWER_METER
    #define REFHW_PM_IRQ_GPIO 26
    #define REFHW_RGBLED_ADDRESS 0x60
    #define ETH_SPI_INTERFACE SPI1
    #define PIN_ETH_SCK 27
    #define PIN_ETH_MOSI 28
    #define PIN_ETH_MISO 29
    #define PIN_ETH_SS 30
    #define PIN_ETH_INT 31
    #define PIN_ETH_RES 32
    #define SDCARD_SPI_INTERFACE SPI1
    #define PIN_SDCARD_SCK 27
    #define PIN_SDCARD_MOSI 28
    #define PIN_SDCARD_MISO 29
    #define PIN_SDCARD_CS 33
    #define PIN_SDCARD_CD 34
    #define REFHW_APP_PIN1 24
    #define REFHW_APP_PIN2 25
    #define REFHW_APP_PIN3 27
    #define REFHW_APP_PIN4 28
    #define ETH_PHY_TYPE ETH_PHY_LAN8720
    #define ETH_PHY_ADDR 0
    #define ETH_PHY_MDC 35
    #define ETH_PHY_MDIO 36
    #define ETH_PHY_POWER 37
    #define ETH_CLK_MODE ETH_CLOCK_GPIO0_IN
    #define REFHW_ETH_TXD0_GPIO 39
    #define KNX2_UART_NUM 1
    #define KNX2_UART_RX_PIN 5
    #define KNX2_UART_TX_PIN 4
    #define SAVE2_INTERRUPT_PIN 6
    #define HW_TEMP_SENSOR
    #define REFHW_NTC_GPIO 45
    #define REFHW_REVISION_ID1_PIN 46
    #define REFHW_REVISION_ID2_PIN 47
    #define REFHW_VENDOR_SENSOR_GPIO 13
    #define OPENKNX_GPIO_NUM 1
    #define OPENKNX_GPIO_TYPES OPENKNX_GPIO_T_PCA9557
    #define OPENKNX_GPIO_ADDRS 0x18
    #define OPENKNX_GPIO_INTS 0xFF
    #define OPENKNX_GPIO_WIRE openknxScheduledWire
    #define OPENKNX_GPIO_CLOCK 400000
    #define OPENKNX_GPIO_SDA 24
    #define OPENKNX_GPIO_SCL 25
    #define HW_PORT_COUNT 5
    #define HW_PORT_1_GPIO 14
    #define HW_PORT_1_LABEL "P1"
    #define HW_PORT_2_GPIO 15
    #define HW_PORT_2_LABEL "P2"
    #define HW_PORT_3_GPIO 16
    #define HW_PORT_3_LABEL "P3"
    #define HW_PORT_4_GPIO 17
    #define HW_PORT_4_LABEL "P4"
    #define HW_PORT_5_GPIO 18
    #define HW_PORT_5_LABEL "IO18 (Relais)"
    #define HW_RELAY_COUNT 1
    #define HW_RELAY_1_GPIO 18
    #define HW_RELAY_1_LABEL "Relais"
    #define HW_RELAY_1_ACTIVE_ON HIGH
    #define OPENKNX_SLED_COUNT 2
    #define OPENKNX_SLED_IDs 10, 11
    #define REFHW_FEATURE_FLAG
    #define REFHW_VARIANT 2
    #define LED_INIT() \
        openknx.leds.addLed(new OpenKNX::Led::Serial(PROG_LED_PIN, OPENKNX_SERIALLED_PIN, PROG_LED_COLOR), OpenKNX::Led::LED_TYPE_PROG); \
        openknx.leds.addLed(new OpenKNX::Led::GPIO(INFO1_LED_PIN, INFO1_LED_PIN_ACTIVE_ON), OpenKNX::Led::LED_TYPE_INFO1); \
        openknx.leds.addLed(new OpenKNX::Led::Serial(INFO2_LED_PIN, OPENKNX_SERIALLED_PIN, INFO2_LED_COLOR), OpenKNX::Led::LED_TYPE_INFO2); \
        openknx.leds.addLed(new OpenKNX::Led::GPIO(INFO3_LED_PIN, INFO3_LED_PIN_ACTIVE_ON), OpenKNX::Led::LED_TYPE_INFO3);
    #ifdef OKNXHW_REFERENCE_APP_BUTTON
        #define REFHW_APP_BUTTON
        #define REFHW_APP_BUTTON_PIN 0x104
    #endif
    #include "HardwareConfig/Code/REFERENCE-All.h"
#endif
