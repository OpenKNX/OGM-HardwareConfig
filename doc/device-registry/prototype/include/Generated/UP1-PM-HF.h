#pragma once
// Generated from the device registry (devices/*.json). Do not edit.

#ifdef DEVICE_UP1_PM_HF
    #define DEVICE_HW_ID 0x1202
    #define DEVICE_ID "UP1-PM-HF"
    #define DEVICE_NAME "OpenKNX UP1 Präsenzmelder+"
    #define HW_INFO_TEXT "KNX-TP-Unterputz-Präsenzmelder für 60-mm-UP-Dosen und 55-mm-Programme. Front: Radarsensor HLK-LD2420, Lichtsensor VEML7700, Entfernungsmesser TOF400, Touch-Taste, RGB-Status-LED. Rückseite: 4 Binäreingänge, Anschluss für Temperatur-/Feuchtesensor."
    #define KNX_SERIAL Serial1
    #define KNX_UART_NUM 0
    #define KNX_UART_RX_PIN 1
    #define KNX_UART_TX_PIN 0
    #define PROG_LED_PIN 6
    #define PROG_LED_PIN_ACTIVE_ON HIGH
    #define PROG_BUTTON_PIN 7
    #define SAVE_INTERRUPT_PIN 5
    #define OPENKNX_BI_GPIO_COUNT 6
    #define OPENKNX_BI_GPIO_PINS 19, 22, 23, 24, 11, 10
    #define OPENKNX_BI_ONLEVEL LOW
    #define OPENKNX_SLED_COUNT 1
    #define OPENKNX_SLED_IDs 10
    #define BLUE_LED_PIN 27
    #define BLUE_LED_PIN_ACTIVE_ON LOW
    #define GREEN_LED_PIN 26
    #define GREEN_LED_PIN_ACTIVE_ON LOW
    #define HF_POWER_PIN 18
    #define HF_SERIAL Serial2
    #define HF_SERIAL_SPEED 115200
    #define HF_UART_RX_PIN 21
    #define HF_UART_TX_PIN 20
    #define I2C_SCL_PIN 29
    #define I2C_SDA_PIN 28
    #define I2C_WIRE Wire
    #define OKNXHW_SENSOR_HF_PWR_PIN
    #define OKNXHW_SENSOR_HF_RX_PIN
    #define OKNXHW_SENSOR_HF_SERIAL Serial2
    #define OKNXHW_SENSOR_HF_TX_PIN
    #define OKNXHW_SENSOR_J40_SCL 11
    #define OKNXHW_SENSOR_J40_SDA 10
    #define OKNXHW_SENSOR_J40_WIRE Wire1
    #define OKNXHW_UP1_CONTROLLER2040
    #define RED_LED_PIN 25
    #define RED_LED_PIN_ACTIVE_ON LOW
    #include "HardwareConfig/Code/UP1-PM-HF.h"
#endif
