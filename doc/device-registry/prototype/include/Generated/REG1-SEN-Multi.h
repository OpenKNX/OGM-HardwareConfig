#pragma once
// Generated from the device registry (devices/*.json). Do not edit.

#ifdef DEVICE_REG1_SEN_MULTI
    #define DEVICE_HW_ID 0x1004
    #define DEVICE_ID "REG1-SEN-Multi"
    #define DEVICE_NAME "OpenKNX REG1 Multisensor"
    #define HW_INFO_TEXT "KNX-TP-Reiheneinbaugerät für die 35-mm-Hutschiene mit Multisensor-Erweiterung: 3 Sensoranschlüsse UART/I2C mit 3,3 V (1× Schraubklemme, 2× RJ10/RJ22), 3 galvanisch getrennte Binäreingänge für potentialfreie Kontakte (S0, Taster, Magnetkontakte)."
    #define KNX_SERIAL Serial1
    #define KNX_UART_NUM 0
    #define KNX_UART_RX_PIN 1
    #define KNX_UART_TX_PIN 0
    #define PROG_LED_PIN 25
    #define PROG_LED_PIN_ACTIVE_ON HIGH
    #define PROG_BUTTON_PIN 23
    #define SAVE_INTERRUPT_PIN 3
    #define INFO1_LED_PIN 6
    #define INFO1_LED_PIN_ACTIVE_ON HIGH
    #define INFO2_LED_PIN 24
    #define INFO2_LED_PIN_ACTIVE_ON HIGH
    #define INFO3_LED_PIN 22
    #define INFO3_LED_PIN_ACTIVE_ON HIGH
    #define FUNC1_BUTTON_PIN 7
    #define OKNXHW_REG1_APP_SEN_MULTI
    #define OKNXHW_REG1_APP_SEN_MULTI_BINARY_INPUT1_PIN REG1_APP_PIN7
    #define OKNXHW_REG1_APP_SEN_MULTI_BINARY_INPUT2_PIN REG1_APP_PIN6
    #define OKNXHW_REG1_APP_SEN_MULTI_BINARY_INPUT3_PIN REG1_APP_PIN5
    #define OKNXHW_REG1_APP_SEN_MULTI_BINARY_INPUT_ONLEVEL HIGH
    #define OKNXHW_REG1_APP_SEN_MULTI_SENSOR1_SCL_RX_PIN REG1_APP_PIN1
    #define OKNXHW_REG1_APP_SEN_MULTI_SENSOR1_SDA_TX_PIN REG1_APP_PIN2
    #define OKNXHW_REG1_APP_SEN_MULTI_SENSOR2_SCL_RX_PIN REG1_APP_PIN3
    #define OKNXHW_REG1_APP_SEN_MULTI_SENSOR2_SDA_TX_PIN REG1_APP_PIN4
    #define OKNXHW_REG1_CONTROLLER2040_V1
    #define OKNXHW_REG1_FRONT_AUTO
    #define OKNXHW_REG1_SENSOR_SCL_RX_PIN (9)
    #define OKNXHW_REG1_SENSOR_SDA_TX_PIN (8)
    #define OPENKNX_LEDCOLOR_CALIBRATION {50, 35, 63}
    #define OPENKNX_SERIALLED_ENABLE
    #define REG1_APP_PIN1 (29)
    #define REG1_APP_PIN2 (28)
    #define REG1_APP_PIN3 (27)
    #define REG1_APP_PIN4 (26)
    #define REG1_APP_PIN5 (18)
    #define REG1_APP_PIN6 (17)
    #define REG1_APP_PIN7 (16)
    #define REG1_FRONT_PIN1 (6)
    #define REG1_FRONT_PIN10 (23)
    #define REG1_FRONT_PIN3 (7)
    #define REG1_FRONT_PIN4 (24)
    #define REG1_FRONT_PIN7 (22)
    #define REG1_FRONT_PIN8 (25)
    #include "HardwareConfig/Code/REG1-SEN-Multi.h"
#endif
