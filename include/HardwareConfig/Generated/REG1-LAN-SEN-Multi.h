#pragma once
// Generated from the device registry (devices/*.json). Do not edit.

#ifdef DEVICE_REG1_LAN_SEN_MULTI
    #define DEVICE_HW_ID 0x1023
    #define DEVICE_ID "REG1-LAN-SEN-Multi"
    #define DEVICE_NAME "OpenKNX REG1 Multisensor LAN"
    #define HW_INFO_TEXT "KNX-IP-Reiheneinbaugerät für die 35-mm-Hutschiene mit 10/100Base-T Ethernet (ESP32) und Multisensor-Erweiterung: 2 Sensoranschlüsse UART/I2C mit 3,3 V (RJ10/RJ22), 3 galvanisch getrennte Binäreingänge (S0, Taster, Magnetkontakte)."
    #define PROG_LED_PIN 0
    #define PROG_LED_COLOR OpenKNX::Led::Color::Red
    #define PROG_BUTTON_PIN 39
    #define SAVE_INTERRUPT_PIN 36
    #define SAVE_POWER_PIN 5
    #define SAVE_POWER_PIN_POWER_OFF LOW
    #define SAVE_POWER_PIN_POWER_ON HIGH
    #define INFO1_LED_PIN 1
    #define INFO1_LED_COLOR OpenKNX::Led::Color::Green
    #define INFO2_LED_PIN 2
    #define INFO2_LED_COLOR OpenKNX::Led::Color::Green
    #define INFO3_LED_PIN 3
    #define INFO3_LED_COLOR OpenKNX::Led::Color::Green
    #define ETH_PHY_TYPE ETH_PHY_GENERIC
    #define ETH_PHY_ADDR 0
    #define ETH_PHY_MDC 33
    #define ETH_PHY_MDIO 32
    #define ETH_PHY_POWER 2
    #define ETH_CLK_MODE ETH_CLOCK_GPIO0_IN
    #define FUNC1_BUTTON_PIN 38
    #define FUNC2_BUTTON_PIN 34
    #define FUNC3_BUTTON_PIN 35
    #define OPENKNX_SERIALLED_ENABLE
    #define OPENKNX_SERIALLED_PIN 4
    #define OPENKNX_SERIALLED_NUM 4
    #define OPENKNX_LEDCOLOR_CALIBRATION {50, 35, 63}
    #define OPENKNX_LEDEFFECT_PULSE_MIN 50
    #define OKNXHW_REG1_APP_SEN_MULTI
    #define OKNXHW_REG1_APP_SEN_MULTI_BINARY_INPUT1_PIN REG1_APP_PIN7
    #define OKNXHW_REG1_APP_SEN_MULTI_BINARY_INPUT2_PIN REG1_APP_PIN6
    #define OKNXHW_REG1_APP_SEN_MULTI_BINARY_INPUT3_PIN REG1_APP_PIN5
    #define OKNXHW_REG1_APP_SEN_MULTI_BINARY_INPUT_ONLEVEL HIGH
    #define OKNXHW_REG1_APP_SEN_MULTI_SENSOR1_SCL_RX_PIN REG1_APP_PIN1
    #define OKNXHW_REG1_APP_SEN_MULTI_SENSOR1_SDA_TX_PIN REG1_APP_PIN2
    #define OKNXHW_REG1_APP_SEN_MULTI_SENSOR2_SCL_RX_PIN REG1_APP_PIN3
    #define OKNXHW_REG1_APP_SEN_MULTI_SENSOR2_SDA_TX_PIN REG1_APP_PIN4
    #define OKNXHW_REG1_CONTROLLERESP_DCU
    #define OKNXHW_REG1_CONTROLLERESP_V00_11
    #define OKNXHW_REG1_FRONT_RGB
    #define REG1_APP_PIN1 (12)
    #define REG1_APP_PIN2 (15)
    #define REG1_APP_PIN3 (13)
    #define REG1_APP_PIN4 (14)
    #define REG1_APP_PIN5 (8)
    #define REG1_APP_PIN6 (7)
    #define REG1_APP_PIN7 (20)
    #define REG1_FRONT_PIN10 (39)
    #define REG1_FRONT_PIN3 (38)
    #define REG1_FRONT_PIN4 (34)
    #define REG1_FRONT_PIN7 (35)
    #define REG1_FRONT_PIN8 (4)
    #include "HardwareConfig/Code/REG1-LAN-SEN-Multi.h"
#endif
