#pragma once
// Generated from the device registry (devices/*.json). Do not edit.

#ifdef DEVICE_REG1_SA_4XSELV
    #define DEVICE_HW_ID 0x1005
    #define DEVICE_ID "REG1-SA-4xSELV"
    #define DEVICE_NAME "OpenKNX REG1 Schaltaktor 4xSELV"
    #define HW_INFO_TEXT "KNX-TP-Reiheneinbaugerät für die 35-mm-Hutschiene: 4 bistabile Wechsler-Relais (NC, NO, COM) für SELV-Stromkreise (2 A bis 30 V DC, 1 A bis 50 V AC) und ein 4-poliger Sensoranschluss (UART/I2C, 3,3 V), auf steckbaren 3,5-mm-Schraubklemmen."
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
    #define OKNXHW_REG1_APP_SA_4XSELV
    #define OKNXHW_REG1_APP_SA_4xSELV_12VADC REG1_APP_PIN3
    #define OKNXHW_REG1_APP_SA_4xSELV_TCA_ADDR 0x20
    #define OKNXHW_REG1_APP_SA_4xSELV_TCA_RES REG1_APP_PIN4
    #define OKNXHW_REG1_APP_SA_4xSELV_TCA_SCL REG1_APP_PIN1
    #define OKNXHW_REG1_APP_SA_4xSELV_TCA_SDA REG1_APP_PIN2
    #define OKNXHW_REG1_APP_SA_4xSELV_TCA_TYPE OPENKNX_GPIO_T_TCA6408
    #define OKNXHW_REG1_CONTROLLER2040_V1
    #define OKNXHW_REG1_FRONT_RGB
    #define OKNXHW_REG1_SENSOR_SCL_RX_PIN (9)
    #define OKNXHW_REG1_SENSOR_SDA_TX_PIN (8)
    #define OPENKNX_SWA_BISTABLE_IMPULSE_LENGTH 50
    #define OPENKNX_SWA_RESET_ACTIVE_ON HIGH
    #define OPENKNX_SWA_SET_ACTIVE_ON HIGH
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
#endif
