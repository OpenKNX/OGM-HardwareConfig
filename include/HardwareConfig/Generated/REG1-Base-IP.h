#pragma once
// Generated from the device registry (devices/*.json). Do not edit.

#ifdef DEVICE_REG1_BASE_IP
    #define DEVICE_HW_ID 0x1010
    #define DEVICE_ID "REG1-Base-IP"
    #define DEVICE_NAME "OpenKNX REG1 Basismodul IP"
    #define HW_INFO_TEXT "KNX-IP-Reiheneinbaugerät für die 35-mm-Hutschiene (IpController2040, Ethernet über SPI) für Anwendungen mit hohem Datenaufkommen und ohne IO, auch außerhalb von KNX einsetzbar."
    #define PROG_LED_PIN 25
    #define PROG_LED_PIN_ACTIVE_ON HIGH
    #define PROG_BUTTON_PIN 23
    #define INFO1_LED_PIN 6
    #define INFO1_LED_PIN_ACTIVE_ON HIGH
    #define INFO2_LED_PIN 24
    #define INFO2_LED_PIN_ACTIVE_ON HIGH
    #define INFO3_LED_PIN 22
    #define INFO3_LED_PIN_ACTIVE_ON HIGH
    #define ETH_SPI_INTERFACE SPI
    #define PIN_ETH_SCK 2
    #define PIN_ETH_MOSI 3
    #define PIN_ETH_MISO 0
    #define PIN_ETH_SS 1
    #define PIN_ETH_INT 5
    #define PIN_ETH_RES 4
    #define FUNC1_BUTTON_PIN 7
    #define OKNXHW_REG1_FRONT_UNIVERSAL
    #define OKNXHW_REG1_IPCONTROLLER2040
    #define REG1_FRONT_PIN1 (6)
    #define REG1_FRONT_PIN10 (23)
    #define REG1_FRONT_PIN3 (7)
    #define REG1_FRONT_PIN4 (24)
    #define REG1_FRONT_PIN7 (22)
    #define REG1_FRONT_PIN8 (25)
    #include "HardwareConfig/Code/REG1-Base-IP.h"
#endif
