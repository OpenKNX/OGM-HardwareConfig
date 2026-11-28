#pragma once
// Generated from the device registry (devices/*.json). Do not edit.

#ifdef DEVICE_REG1_BASE
    #define DEVICE_HW_ID 0x1003
    #define DEVICE_ID "REG1-Base"
    #define DEVICE_NAME "OpenKNX REG1 Basismodul"
    #define HW_INFO_TEXT "KNX-TP-Reiheneinbaugerät für die 35-mm-Hutschiene für Anwendungen ohne oder mit wenig IO: ein 4-poliger Sensoranschluss (UART/I2C, 3,3 V) auf steckbarer 3,5-mm-Schraubklemme."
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
    #include "HardwareConfig/Code/REG1-Base.h"
#endif
