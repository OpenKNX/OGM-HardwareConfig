#pragma once
// Generated from the device registry (devices/*.json). Do not edit.

#ifdef DEVICE_REG1_GW_RS485
    #define DEVICE_HW_ID 0x1007
    #define DEVICE_ID "REG1-GW-RS485"
    #define DEVICE_NAME "OpenKNX REG1 RS485 Gateway"
    #define HW_INFO_TEXT "KNX-TP-Reiheneinbaugerät für die 35-mm-Hutschiene: RS485-/Modbus-RTU-Gateway, RS485 galvanisch von KNX getrennt und busversorgt, 4 isolierte Binäreingänge für potentialfreie Kontakte (z. B. S0), I2C/UART-Sensoranschluss (u. a. SML)."
    #define KNX_SERIAL Serial1
    #define KNX_UART_NUM 0
    #define KNX_UART_RX_PIN 1
    #define KNX_UART_TX_PIN 0
    #define PROG_LED_PIN 0
    #define PROG_LED_COLOR OpenKNX::Led::Color::Red
    #define PROG_BUTTON_PIN 23
    #define SAVE_INTERRUPT_PIN 3
    #define INFO1_LED_PIN 1
    #define INFO1_LED_COLOR OpenKNX::Led::Color::Green
    #define INFO2_LED_PIN 2
    #define INFO2_LED_COLOR OpenKNX::Led::Color::Green
    #define INFO3_LED_PIN 3
    #define INFO3_LED_COLOR OpenKNX::Led::Color::Green
    #define FUNC1_BUTTON_PIN 7
    #define FUNC2_BUTTON_PIN 24
    #define FUNC3_BUTTON_PIN 22
    #define OPENKNX_SERIALLED_ENABLE
    #define OPENKNX_SERIALLED_PIN 25
    #define OPENKNX_SERIALLED_NUM 4
    #define OPENKNX_LEDCOLOR_CALIBRATION {50, 35, 63}
    #define OPENKNX_LEDEFFECT_PULSE_MIN 50
    #define OKNXHW_REG1_APP_GW_RS485_BINARY_INPUT1_PIN REG1_APP_PIN7
    #define OKNXHW_REG1_APP_GW_RS485_BINARY_INPUT2_PIN REG1_APP_PIN6
    #define OKNXHW_REG1_APP_GW_RS485_BINARY_INPUT3_PIN REG1_APP_PIN5
    #define OKNXHW_REG1_APP_GW_RS485_BINARY_INPUT4_PIN REG1_APP_PIN4
    #define OKNXHW_REG1_APP_GW_RS485_BINARY_INPUT_ONLEVEL LOW
    #define OKNXHW_REG1_APP_RS485
    #define OKNXHW_REG1_CONTROLLER2040_V1
    #define OKNXHW_REG1_FRONT_RGB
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
    #define RS485_UART_DIR_PIN REG1_APP_PIN2
    #define RS485_UART_RX_PIN REG1_APP_PIN3
    #define RS485_UART_TX_PIN REG1_APP_PIN1
#endif
