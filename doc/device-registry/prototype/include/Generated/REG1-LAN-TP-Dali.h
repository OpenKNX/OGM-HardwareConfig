#pragma once
// Generated from the device registry (devices/*.json). Do not edit.

#ifdef DEVICE_REG1_LAN_TP_DALI
    #define DEVICE_HW_ID 0x1020
    #define DEVICE_ID "REG1-LAN-TP-Dali"
    #define DEVICE_NAME "OpenKNX REG1 Dali Gateway LAN"
    #define HW_INFO_TEXT "KNX-TP-Reiheneinbaugerät für die 35-mm-Hutschiene mit 10/100Base-T Ethernet (ESP32), komplett busversorgt, mit DALI-Erweiterung REG1-App-2xDali (zwei DALI-Anschlüsse) für den Einsatz als KNX/DALI-Gateway."
    #define KNX_UART_NUM 1
    #define KNX_UART_RX_PIN 37
    #define KNX_UART_TX_PIN 5
    #define PROG_LED_PIN 0
    #define PROG_LED_COLOR OpenKNX::Led::Color::Red
    #define PROG_BUTTON_PIN 39
    #define SAVE_INTERRUPT_PIN 36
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
    #define OKNXHW_REG1_APP_2XDALI
    #define OKNXHW_REG1_APP_DALI2_RX REG1_APP_PIN5
    #define OKNXHW_REG1_APP_DALI2_TX REG1_APP_PIN4
    #define OKNXHW_REG1_APP_DALI_RX REG1_APP_PIN7
    #define OKNXHW_REG1_APP_DALI_TX REG1_APP_PIN6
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
#endif
