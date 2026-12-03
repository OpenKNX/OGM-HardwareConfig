#pragma once
// Generated from the device registry (devices/*.json). Do not edit.

#ifdef DEVICE_UP1_GW_RS485
    #define DEVICE_HW_ID 0x1221
    #define DEVICE_ID "UP1-GW-RS485"
    #define DEVICE_NAME "OpenKNX UP1 RS485 Gateway"
    #define HW_INFO_TEXT "KNX-TP-Unterputzgerät: RS485-/Modbus-RTU-Gateway, RS485 galvanisch von KNX getrennt und busversorgt, ein isolierter Binäreingang für potentialfreie Kontakte, I2C-Anschluss für einen Temperatur-/Feuchtesensor."
    #define KNX_SERIAL Serial1
    #define KNX_UART_NUM 0
    #define KNX_UART_RX_PIN 1
    #define KNX_UART_TX_PIN 0
    #define PROG_LED_PIN 6
    #define PROG_LED_PIN_ACTIVE_ON HIGH
    #define PROG_BUTTON_PIN 7
    #define SAVE_INTERRUPT_PIN 5
    #define OPENKNX_BI_GPIO_COUNT 1
    #define OPENKNX_BI_GPIO_PINS 18
    #define OPENKNX_BI_ONLEVEL LOW
    #define I2C_SCL_PIN 17
    #define I2C_SDA_PIN 16
    #define I2C_WIRE Wire
    #define OKNXHW_UP1_CONTROLLER2040
    #define RS485_SERIAL Serial2
    #define RS485_UART_DIR_PIN (22)
    #define RS485_UART_RX_PIN (21)
    #define RS485_UART_TX_PIN (20)
#endif
