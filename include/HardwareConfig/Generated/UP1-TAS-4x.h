#pragma once
// Generated from the device registry (devices/*.json). Do not edit.

#ifdef DEVICE_UP1_TAS_4X
    #define DEVICE_HW_ID 0x1203
    #define DEVICE_ID "UP1-TAS-4x"
    #define DEVICE_NAME "OpenKNX UP1 Taster"
    #define HW_INFO_TEXT "KNX-TP-Gerät für 60-mm-UP-Dosen und 55-mm-Programme mit Tastwippen: 4 Taster, 2 RGB-Status-LEDs, erweiterbar um ein zweites 55-mm-Feld (insgesamt 8 Taster, 4 LEDs); 2 Binäreingänge, I2C-Anschluss für Temperatur-/Feuchtesensor."
    #define KNX_SERIAL Serial1
    #define KNX_UART_NUM 0
    #define KNX_UART_RX_PIN 1
    #define KNX_UART_TX_PIN 0
    #define PROG_LED_PIN 5
    #define PROG_LED_PIN_ACTIVE_ON HIGH
    #define PROG_BUTTON_PIN 4
    #define SAVE_INTERRUPT_PIN 2
    #define OPENKNX_BI_GPIO_COUNT 2
    #define OPENKNX_BI_GPIO_PINS 9, 8
    #define OPENKNX_BI_ONLEVEL LOW
    #define OPENKNX_SLED_COUNT 4
    #define OPENKNX_SLED_IDs 10, 11, 12, 13
    #define I2C_SCL_PIN 13
    #define I2C_SDA_PIN 12
    #define I2C_WIRE Wire
    #define LED1_ACTIVE_ON LOW
    #define LED1_B_PIN 19
    #define LED1_EXT_ACTIVE_ON LOW
    #define LED1_EXT_B_PIN 22
    #define LED1_EXT_G_PIN 24
    #define LED1_EXT_R_PIN 25
    #define LED1_G_PIN 17
    #define LED1_R_PIN 18
    #define LED2_ACTIVE_ON LOW
    #define LED2_B_PIN 7
    #define LED2_EXT_ACTIVE_ON LOW
    #define LED2_EXT_B_PIN 15
    #define LED2_EXT_G_PIN 14
    #define LED2_EXT_R_PIN 20
    #define LED2_G_PIN 11
    #define LED2_R_PIN 10
    #define TASTE1_EXT_PIN 21
    #define TASTE1_PIN 26
    #define TASTE2_EXT_PIN 23
    #define TASTE2_PIN 27
    #define TASTE3_EXT_PIN 16
    #define TASTE3_PIN 29
    #define TASTE4_EXT_PIN 6
    #define TASTE4_PIN 28
    #include "HardwareConfig/Code/UP1-TAS-4x.h"
#endif
