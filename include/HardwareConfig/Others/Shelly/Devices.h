#pragma once
/**
 * OpenKNX Hardware definition header file
 *
 * File: Others/Shelly/Devices.h
 * Hardware: Shelly (Allterco Robotics), Plus / Gen3 / Gen4 series, ESP32 / ESP32-C3 / ESP32-C6, KNX over IP (WiFi)
 * Responsible: <tbd>
 *
 * Pinout source: ESPHome device database (github.com/esphome/esphome-devices, src/docs/devices/<device>/index.md).
 * Not measured on a device by OpenKNX. Check each pin on the bench before a release.
 *
 * HW-ID group 0x25xx (Shelly): group table in README.md.
 *
 * ATTENTION:
 *    Do not include this file directly.
 *    It will be included by the HardwareConfig.h file.
 *
 * Generic defines read by the hardware profile generator (OGM-HardwareConfig/generator):
 *    HW_RELAY_COUNT          number of relays            -> Value "Relays"       (%HWP_VAL_Relays_GE_n%)
 *    HW_POWER_METER          power metering chip present -> Capability "PowerMeter"  (%HWP_CAP_PowerMeter%)
 *    HW_POWER_FREQUENCY      power meter measures the line frequency -> Capability "PowerFrequency"
 *    HW_POWER_FACTOR         power meter measures the power factor   -> Capability "PowerFactor"
 *    HW_TEMP_SENSOR          device temperature (NTC)    -> Capability "Temperature" (%HWP_CAP_Temperature%)
 *    DEVICE_THIRD_PARTY      third-party hardware        -> Capability "ThirdParty" (bit 0 of the device query)
 *    HW_BLE                  Bluetooth LE radio          -> e.g. Capability "Ble" (all Shellys: ESP32 / ESP32-C3 / ESP32-C6)
 *    HW_RELAY_<n>_GPIO / _LABEL  hard-wired relays (README "Ports"), read by hwRelayGpio() and the conflict check
 *    OPENKNX_BI_GPIO_COUNT   number of switch inputs     -> Value "BinaryInputs" (Common.caps.xml)
 *    OPENKNX_SLED_COUNT      number of status LEDs       -> Value "StatusLeds"   (Common.caps.xml)
 *
 * Module defines, set directly like the other board headers (REG1, UP1):
 *    OPENKNX_SWA_*           switch actuator (OFM-SwitchActuator): relays and NTC (OPENKNX_SWA_NTC_*, series resistor to
 *                            VCC, NTC to GND; values from ESPHome/Tasmota, not calibrated)
 *    OPENKNX_PWR_*           power measurement (OFM-PowerSensor): channel count (independent of the relays, measuring
 *                            channel n belongs to relay n if there is one) and the power metering chip
 *                            (OPENKNX_PWR_ADE7953_* / _BL0937_* / _BL0942_UART*; the module selects the driver by them)
 *    OPENKNX_BI_*            binary inputs (OFM-BinaryInput), the switch inputs
 *    OPENKNX_SLED_*          status LEDs (OFM-StatusLED), the LED ring of the Plug S Gen3
 *    LEDMODULE_*             LED dimmer (OFM-LedModule): driver, outputs, colour temperature table (Multicolor Bulb Gen3)
 * Other vendor pins without a module carry the prefix SHELLY_.
 */

#pragma region "Shelly Plus (ESP32, 4 MB flash)"

#ifdef DEVICE_SHELLY_PLUS_1
    // ============================================================================
    // Shelly Plus 1 - 1 relay (potential-free), 1 switch input, no power metering
    // ============================================================================
    //   GPIO0  - LED (inverted), Add-On DATA out     GPIO25 - Button (inverted, pull-up)
    //   GPIO1  - Add-On DATA in (UART0 TX)           GPIO26 - Relay
    //   GPIO3  - Add-On ANALOG IN (UART0 RX)         GPIO32 - NTC (ADC)
    //   GPIO4  - Switch input                        GPIO33 - Relay supply voltage sense (ADC)
    //   GPIO19 - Add-On DIGITAL IN
    // ============================================================================
    #define DEVICE_HW_ID 0x2500
    #define HW_INFO_LOGO "HardwareConfig/Others/Shelly/logo.png" // device card picture (<InfoImage>), found like an #include
    #define DEVICE_THIRD_PARTY
    #define DEVICE_ID "SHELLY-PLUS-1"
    #define DEVICE_NAME "Shelly Plus 1"
    #define DEVICE_FLASH_SIZE_MB 4
    #define HW_INFO_TEXT "Shelly Plus 1: 1 Relais (potentialfrei), 1 Schalteingang, Gerätetemperatur. KNX über WLAN."
    #define HW_INFO_URL "https://www.shelly.com"

    #define HW_RELAY_COUNT 1
    #define HW_RELAY_1_GPIO 26
    #define HW_RELAY_1_LABEL "O1"
    #define OPENKNX_SWA_CHANNEL_COUNT HW_RELAY_COUNT
    #define OPENKNX_SWA_SET_PINS HW_RELAY_1_GPIO
    #define OPENKNX_SWA_SET_ACTIVE_ON HIGH
    #define OPENKNX_SWA_MONOSTABLE // one pin per relay, active while the relay is on

    #define OPENKNX_BI_GPIO_COUNT 1
    #define OPENKNX_BI_GPIO_PINS 4 // SW
    #define OPENKNX_BI_ONLEVEL HIGH

    #define HW_TEMP_SENSOR
    #define OPENKNX_SWA_NTC_PIN 32
    // 10k series resistor, NTC 10k at 25 °C, B 3350 (ESPHome and Tasmota)
    #define OPENKNX_SWA_NTC_SERIES_RESISTOR 10000.0f
    #define OPENKNX_SWA_NTC_NOMINAL_RESISTANCE 10000.0f
    #define OPENKNX_SWA_NTC_NOMINAL_TEMP 25.0f
    #define OPENKNX_SWA_NTC_BETA 3350.0f
    #define SHELLY_SUPPLY_SENSE_GPIO 33

    #define SHELLY_ADDON_DATA_OUT_GPIO 0 // shared with the LED
    #define SHELLY_ADDON_DATA_IN_GPIO 1  // UART0 TX: no serial debug with the Add-On
    #define SHELLY_ADDON_ANALOG_GPIO 3   // UART0 RX
    #define SHELLY_ADDON_DIGITAL_GPIO 19
#endif

#ifdef DEVICE_SHELLY_PLUS_1PM
    // ============================================================================
    // Shelly Plus 1PM - 1 relay, 1 switch input, power metering (BL0937)
    // ============================================================================
    //   GPIO0  - LED (inverted), Add-On DATA out     GPIO19 - Add-On DIGITAL IN
    //   GPIO1  - Add-On DATA in (UART0 TX)           GPIO23 - BL0937 SEL (inverted)
    //   GPIO3  - Add-On ANALOG IN (UART0 RX)         GPIO25 - Button (inverted, pull-up)
    //   GPIO4  - Switch input                        GPIO26 - Relay
    //   GPIO5  - BL0937 CF                           GPIO32 - NTC (ADC)
    //   GPIO18 - BL0937 CF1                          GPIO33 - Relay supply voltage sense (ADC)
    // PCB v0.1.9 (single core, 160 MHz) and v0.2.0 (dual core, 240 MHz): same pins
    // ============================================================================
    #define DEVICE_HW_ID 0x2501
    #define HW_INFO_LOGO "HardwareConfig/Others/Shelly/logo.png" // device card picture (<InfoImage>), found like an #include
    #define DEVICE_THIRD_PARTY
    #define DEVICE_ID "SHELLY-PLUS-1PM"
    #define DEVICE_NAME "Shelly Plus 1PM"
    #define DEVICE_FLASH_SIZE_MB 4
    #define HW_INFO_TEXT "Shelly Plus 1PM: 1 Relais, 1 Schalteingang, Leistungsmessung, Gerätetemperatur. KNX über WLAN."
    #define HW_INFO_URL "https://www.shelly.com"

    #define HW_RELAY_COUNT 1
    #define HW_RELAY_1_GPIO 26
    #define HW_RELAY_1_LABEL "O1"
    #define OPENKNX_SWA_CHANNEL_COUNT HW_RELAY_COUNT
    #define OPENKNX_SWA_SET_PINS HW_RELAY_1_GPIO
    #define OPENKNX_SWA_SET_ACTIVE_ON HIGH
    #define OPENKNX_SWA_MONOSTABLE // one pin per relay, active while the relay is on

    #define OPENKNX_BI_GPIO_COUNT 1
    #define OPENKNX_BI_GPIO_PINS 4 // SW
    #define OPENKNX_BI_ONLEVEL HIGH

    #define HW_POWER_METER
    #define OPENKNX_PWR_CHANNEL_COUNT 1 // measuring channels (OFM-PowerSensor), measuring channel n belongs to relay n
    #define OPENKNX_SWA_OVERLOAD_CURRENT 16000 // mA, highest current of the relay (datasheet 16 A), overload protection of the switch actuator
    #define OPENKNX_PWR_BL0937_CF_PINS 5   // active power, pulse output
    #define OPENKNX_PWR_BL0937_CF1_PINS 18 // current/voltage, pulse output
    #define OPENKNX_PWR_BL0937_SEL_PINS 23 // low = current, high = voltage
    #define OPENKNX_PWR_BL0937_SEL_CURRENT LOW
    // start values from the community (ESPHome), calibrate if necessary
    #define OPENKNX_PWR_BL0937_SHUNT 0.001f
    #define OPENKNX_PWR_BL0937_VOLTAGE_DIVIDER 1925.0f

    #define HW_TEMP_SENSOR
    #define OPENKNX_SWA_NTC_PIN 32
    // 10k series resistor, NTC 10k at 25 °C, B 3350 (ESPHome and Tasmota)
    #define OPENKNX_SWA_NTC_SERIES_RESISTOR 10000.0f
    #define OPENKNX_SWA_NTC_NOMINAL_RESISTANCE 10000.0f
    #define OPENKNX_SWA_NTC_NOMINAL_TEMP 25.0f
    #define OPENKNX_SWA_NTC_BETA 3350.0f
    #define SHELLY_SUPPLY_SENSE_GPIO 33
#endif

// Plus 2PM: PCB v0.1.5 and v0.1.9 differ in 5 pins (button, switch 1, I2C SDA, ADE7953 IRQ, NTC).
// Different assembly = own HW-ID (README rule); the device query then tells ETS which PCB it is.
#ifdef DEVICE_SHELLY_PLUS_2PM_V015
    // ============================================================================
    // Shelly Plus 2PM, PCB v0.1.5 (sold until 2022) - 2 relays or 1 cover, 2 inputs, ADE7953
    // ============================================================================
    //   GPIO0  - LED (inverted)        GPIO13 - Relay 1          GPIO27 - Button (inverted, pull-up)
    //   GPIO2  - Switch 1 input        GPIO18 - Switch 2 input   GPIO33 - I2C SDA (ADE7953)
    //   GPIO12 - Relay 2               GPIO25 - I2C SCL          GPIO36 - ADE7953 IRQ (input only)
    //                                                            GPIO37 - NTC (input only)
    // ============================================================================
    #define DEVICE_HW_ID 0x2502
    #define HW_INFO_LOGO "HardwareConfig/Others/Shelly/logo.png" // device card picture (<InfoImage>), found like an #include
    #define DEVICE_THIRD_PARTY
    #define DEVICE_ID "SHELLY-PLUS-2PM-V015"
    #define DEVICE_NAME "Shelly Plus 2PM (PCB v0.1.5)"
    #define DEVICE_FLASH_SIZE_MB 4
    #define HW_INFO_TEXT "Shelly Plus 2PM (PCB v0.1.5): 2 Relais oder 1 Jalousie, 2 Schalteingänge, Leistungsmessung, Gerätetemperatur. KNX über WLAN."
    #define HW_INFO_URL "https://www.shelly.com"

    #define HW_RELAY_COUNT 2
    #define HW_RELAY_1_GPIO 13
    #define HW_RELAY_1_LABEL "O1"
    #define HW_RELAY_2_GPIO 12
    #define HW_RELAY_2_LABEL "O2"
    #define OPENKNX_SWA_CHANNEL_COUNT HW_RELAY_COUNT
    #define OPENKNX_SWA_SET_PINS HW_RELAY_1_GPIO, HW_RELAY_2_GPIO
    #define OPENKNX_SWA_SET_ACTIVE_ON HIGH
    #define OPENKNX_SWA_MONOSTABLE // one pin per relay, active while the relay is on

    #define OPENKNX_BI_GPIO_COUNT 2
    #define OPENKNX_BI_GPIO_PINS 2, 18 // SW1, SW2
    #define OPENKNX_BI_ONLEVEL HIGH

    #define HW_POWER_METER
    #define OPENKNX_PWR_CHANNEL_COUNT 2 // measuring channels (OFM-PowerSensor), measuring channel n belongs to relay n
    #define OPENKNX_SWA_OVERLOAD_CURRENT 10000 // mA, highest current of the relay (datasheet 10 A per channel), overload protection of the switch actuator
    #define HW_POWER_FREQUENCY // ADE7953: line frequency
    #define HW_POWER_FACTOR    // ADE7953: power factor
    #define OPENKNX_PWR_ADE7953_SDA_PIN 33
    #define OPENKNX_PWR_ADE7953_SCL_PIN 25
    #define OPENKNX_PWR_ADE7953_IRQ_PIN 36
    // channel assignment assumed like PCB v0.1.9 (not confirmed)
    #define OPENKNX_PWR_ADE7953_CHANNELS 1, 0

    #define HW_TEMP_SENSOR
    #define OPENKNX_SWA_NTC_PIN 37
    // Tasmota template "AdcParam1 2,32000,40000,3350": 32k series resistor, NTC 40k at 25 °C, B 3350 (not confirmed)
    #define OPENKNX_SWA_NTC_SERIES_RESISTOR 32000.0f
    #define OPENKNX_SWA_NTC_NOMINAL_RESISTANCE 40000.0f
    #define OPENKNX_SWA_NTC_NOMINAL_TEMP 25.0f
    #define OPENKNX_SWA_NTC_BETA 3350.0f

    #define SHELLY_BUTTON_GPIO 27
#endif

#ifdef DEVICE_SHELLY_PLUS_2PM_V019
    // ============================================================================
    // Shelly Plus 2PM, PCB v0.1.9 (sold since 2022) - 2 relays or 1 cover, 2 inputs, ADE7953
    // ============================================================================
    //   GPIO0  - LED (inverted)        GPIO13 - Relay 1          GPIO26 - I2C SDA (ADE7953)
    //   GPIO4  - Button (inv., pull-up) GPIO18 - Switch 2 input  GPIO27 - ADE7953 IRQ
    //   GPIO5  - Switch 1 input        GPIO22 - Add-On DIGITAL IN GPIO35 - NTC (input only)
    //   GPIO12 - Relay 2               GPIO25 - I2C SCL
    // ============================================================================
    #define DEVICE_HW_ID 0x2503
    #define HW_INFO_LOGO "HardwareConfig/Others/Shelly/logo.png" // device card picture (<InfoImage>), found like an #include
    #define DEVICE_THIRD_PARTY
    #define DEVICE_ID "SHELLY-PLUS-2PM"
    #define DEVICE_NAME "Shelly Plus 2PM (PCB v0.1.9)"
    #define DEVICE_FLASH_SIZE_MB 4
    #define HW_INFO_TEXT "Shelly Plus 2PM (PCB v0.1.9): 2 Relais oder 1 Jalousie, 2 Schalteingänge, Leistungsmessung, Gerätetemperatur. KNX über WLAN."
    #define HW_INFO_URL "https://www.shelly.com"

    #define HW_RELAY_COUNT 2
    #define HW_RELAY_1_GPIO 13
    #define HW_RELAY_1_LABEL "O1"
    #define HW_RELAY_2_GPIO 12
    #define HW_RELAY_2_LABEL "O2"
    #define OPENKNX_SWA_CHANNEL_COUNT HW_RELAY_COUNT
    #define OPENKNX_SWA_SET_PINS HW_RELAY_1_GPIO, HW_RELAY_2_GPIO
    #define OPENKNX_SWA_SET_ACTIVE_ON HIGH
    #define OPENKNX_SWA_MONOSTABLE // one pin per relay, active while the relay is on

    #define OPENKNX_BI_GPIO_COUNT 2
    #define OPENKNX_BI_GPIO_PINS 5, 18 // SW1, SW2
    #define OPENKNX_BI_ONLEVEL HIGH

    #define HW_POWER_METER
    #define OPENKNX_PWR_CHANNEL_COUNT 2 // measuring channels (OFM-PowerSensor), measuring channel n belongs to relay n
    #define OPENKNX_SWA_OVERLOAD_CURRENT 10000 // mA, highest current of the relay (datasheet 10 A per channel), overload protection of the switch actuator
    #define HW_POWER_FREQUENCY // ADE7953: line frequency
    #define HW_POWER_FACTOR    // ADE7953: power factor
    #define OPENKNX_PWR_ADE7953_SDA_PIN 26
    #define OPENKNX_PWR_ADE7953_SCL_PIN 25
    #define OPENKNX_PWR_ADE7953_IRQ_PIN 27
    // according to ESPHome channel B measures O1 and channel A O2 (reversed on devices from Austria 2024)
    #define OPENKNX_PWR_ADE7953_CHANNELS 1, 0

    #define HW_TEMP_SENSOR
    #define OPENKNX_SWA_NTC_PIN 35
    // 10k series resistor, NTC 10k at 25 °C (desoldered and measured according to ESPHome/blakadder), B 3350 estimated
    #define OPENKNX_SWA_NTC_SERIES_RESISTOR 10000.0f
    #define OPENKNX_SWA_NTC_NOMINAL_RESISTANCE 10000.0f
    #define OPENKNX_SWA_NTC_NOMINAL_TEMP 25.0f
    #define OPENKNX_SWA_NTC_BETA 3350.0f

    #define SHELLY_BUTTON_GPIO 4
#endif

#ifdef DEVICE_SHELLY_PLUS_I4
    // ============================================================================
    // Shelly Plus i4 - 4 switch inputs, no relay
    // ============================================================================
    //   GPIO12 - Switch 1 input        GPIO27 - Switch 3 input
    //   GPIO14 - Switch 2 input        GPIO26 - Switch 4 input
    // Button / LED pins are not in the source; PROG_BUTTON_PIN stays open until measured.
    // ============================================================================
    #define DEVICE_HW_ID 0x2504
    #define HW_INFO_LOGO "HardwareConfig/Others/Shelly/logo.png" // device card picture (<InfoImage>), found like an #include
    #define DEVICE_THIRD_PARTY
    #define DEVICE_ID "SHELLY-PLUS-I4"
    #define DEVICE_NAME "Shelly Plus i4"
    #define DEVICE_FLASH_SIZE_MB 4
    #define HW_INFO_TEXT "Shelly Plus i4: 4 Schalteingänge, kein Relais. KNX über WLAN."
    #define HW_INFO_URL "https://www.shelly.com"

    #define HW_RELAY_COUNT 0
    #define OPENKNX_SWA_CHANNEL_COUNT HW_RELAY_COUNT

    #define OPENKNX_BI_GPIO_COUNT 4
    #define OPENKNX_BI_GPIO_PINS 12, 14, 27, 26 // SW1, SW2, SW3, SW4
    #define OPENKNX_BI_ONLEVEL HIGH

    // no LED documented: no automatic LED configuration (programming mode via web interface or console)
    #define OPENKNX_LED_NO_AUTOCONF
#endif

#ifdef DEVICE_SHELLY_PLUS_PLUG_S
    // ============================================================================
    // Shelly Plus Plug S - plug, 1 relay, power metering (BL0937), RGB ring (2 x 2 WS2812)
    // ============================================================================
    //   GPIO4  - Relay                 GPIO22 - BL0937 CF1
    //   GPIO9  - Button (inverted, pull-up, used as switch input)    GPIO25 - LED ring WS2812, LEDs 1 and 2
    //   GPIO10 - BL0937 CF             GPIO26 - LED ring WS2812, LEDs 3 and 4 (not used)
    //   GPIO19 - BL0937 SEL (inverted) GPIO33 - NTC (ADC)
    // Source: ESPHome device page shelly-plus-plug-s (BL0937 voltage_divider 1830, current_resistor 0.001, NTC 10k/10k/B
    // 3350). Not measured on a device by OpenKNX.
    // The LEDs are two chains of 2 WS2812 each; OGM-Common drives only one chain, so only GPIO25 is used (2 status LEDs,
    // the prog LED lights both). The chain on GPIO26 stays dark.
    // Shelly keeps the partition table at 0x8000 like the other Plus devices (OpenKNX-Firmware-Loader group gen2).
    // ============================================================================
    #define DEVICE_HW_ID 0x2505
    #define HW_INFO_LOGO "HardwareConfig/Others/Shelly/logo.png" // device card picture (<InfoImage>), found like an #include
    #define DEVICE_THIRD_PARTY
    #define DEVICE_ID "SHELLY-PLUS-PLUG-S"
    #define DEVICE_NAME "Shelly Plus Plug S"
    #define DEVICE_FLASH_SIZE_MB 4
    #define HW_INFO_TEXT "Shelly Plus Plug S: Zwischenstecker, 1 Relais, Taste als Eingang, Leistungsmessung, Gerätetemperatur, LED-Ring. KNX über WLAN."
    #define HW_INFO_URL "https://www.shelly.com"

    #define HW_RELAY_COUNT 1
    #define HW_RELAY_1_GPIO 4
    #define HW_RELAY_1_LABEL "O1"
    #define OPENKNX_SWA_CHANNEL_COUNT HW_RELAY_COUNT
    #define OPENKNX_SWA_SET_PINS HW_RELAY_1_GPIO
    #define OPENKNX_SWA_SET_ACTIVE_ON HIGH
    #define OPENKNX_SWA_MONOSTABLE // one pin per relay, active while the relay is on

    // the button on the side is the switch input (reachable from outside), not the prog button, like the Plug S Gen3: no
    // prog button, prog mode via the web interface or the console
    #define OPENKNX_BI_GPIO_COUNT 1
    #define OPENKNX_BI_GPIO_PINS 9 // Taste (inverted, pull-up)
    #define OPENKNX_BI_ONLEVEL LOW

    #define HW_POWER_METER
    #define OPENKNX_PWR_CHANNEL_COUNT 1 // measuring channels (OFM-PowerSensor), measuring channel n belongs to relay n
    #define OPENKNX_SWA_OVERLOAD_CURRENT 12000 // mA, highest current of the relay (datasheet 12 A), overload protection of the switch actuator
    #define OPENKNX_PWR_BL0937_CF_PINS 10  // active power, pulse output
    #define OPENKNX_PWR_BL0937_CF1_PINS 22 // current/voltage, pulse output
    #define OPENKNX_PWR_BL0937_SEL_PINS 19 // low = current, high = voltage
    #define OPENKNX_PWR_BL0937_SEL_CURRENT LOW
    // start values from the community (ESPHome), calibrate if necessary
    #define OPENKNX_PWR_BL0937_SHUNT 0.001f
    #define OPENKNX_PWR_BL0937_VOLTAGE_DIVIDER 1830.0f

    #define HW_TEMP_SENSOR
    #define OPENKNX_SWA_NTC_PIN 33
    // 10k series resistor, NTC 10k at 25 °C, B 3350 (ESPHome)
    #define OPENKNX_SWA_NTC_SERIES_RESISTOR 10000.0f
    #define OPENKNX_SWA_NTC_NOMINAL_RESISTANCE 10000.0f
    #define OPENKNX_SWA_NTC_NOMINAL_TEMP 25.0f
    #define OPENKNX_SWA_NTC_BETA 3350.0f

    #define SHELLY_LED_RING_GPIO 25   // WS2812, LEDs 1 and 2
    #define SHELLY_LED_RING_2_GPIO 26 // WS2812, LEDs 3 and 4 (not used, see above)
    #define SHELLY_LED_RING_COUNT 2
    // status LEDs (OFM-StatusLED) and prog LED like the Plug S Gen3 (src/ShellyStatusLed.cpp of OAM-Shelly)
    #define OPENKNX_SLED_COUNT SHELLY_LED_RING_COUNT
    #define OPENKNX_SLED_IDs 10, 11
    #define OPENKNX_SERIALLED_ENABLE
    #define OPENKNX_SERIALLED_PIN SHELLY_LED_RING_GPIO
    #define OPENKNX_SERIALLED_NUM SHELLY_LED_RING_COUNT
    #define PROG_LED_PIN 0
    #define PROG_LED_COLOR OpenKNX::Led::Color::Red
#endif

#pragma endregion

#pragma region "Shelly Gen3 (ESP32-C3, 8 MB flash)"

#ifdef DEVICE_SHELLY_PLUS_1_MINI
    // ============================================================================
    // Shelly Plus 1 Mini - 1 relay (potential-free), 1 switch input (ESP32-C3, 4 MB)
    // ============================================================================
    //   GPIO0  - LED (inverted)        GPIO7  - Relay
    //   GPIO1  - Button (inverted, pull-up)                          GPIO10 - Switch input SW
    //   GPIO3  - NTC (ADC)
    // Source: board init of the Shelly firmware Plus1Mini 1.7.6 (matches the ESPHome device page). Not measured on a device.
    // Shelly keeps the partition table at 0x8000 with the Gen2 layout (OpenKNX-Firmware-Loader group gen2c3).
    // ============================================================================
    #define DEVICE_HW_ID 0x2506
    #define HW_INFO_LOGO "HardwareConfig/Others/Shelly/logo.png" // device card picture (<InfoImage>), found like an #include
    #define DEVICE_THIRD_PARTY
    #define DEVICE_ID "SHELLY-PLUS-1-MINI"
    #define DEVICE_NAME "Shelly Plus 1 Mini"
    #define DEVICE_FLASH_SIZE_MB 4
    #define HW_INFO_TEXT "Shelly Plus 1 Mini: 1 Relais (potentialfrei), 1 Schalteingang, Gerätetemperatur. KNX über WLAN."
    #define HW_INFO_URL "https://www.shelly.com"

    #define HW_RELAY_COUNT 1
    #define HW_RELAY_1_GPIO 7
    #define HW_RELAY_1_LABEL "O"
    #define OPENKNX_SWA_CHANNEL_COUNT HW_RELAY_COUNT
    #define OPENKNX_SWA_SET_PINS HW_RELAY_1_GPIO
    #define OPENKNX_SWA_SET_ACTIVE_ON HIGH
    #define OPENKNX_SWA_MONOSTABLE // one pin per relay, active while the relay is on

    #define OPENKNX_BI_GPIO_COUNT 1
    #define OPENKNX_BI_GPIO_PINS 10 // SW
    #define OPENKNX_BI_ONLEVEL HIGH

    #define HW_TEMP_SENSOR
    #define OPENKNX_SWA_NTC_PIN 3
    // 10k series resistor, NTC 10k at 25 °C, B 3350 (ESPHome)
    #define OPENKNX_SWA_NTC_SERIES_RESISTOR 10000.0f
    #define OPENKNX_SWA_NTC_NOMINAL_RESISTANCE 10000.0f
    #define OPENKNX_SWA_NTC_NOMINAL_TEMP 25.0f
    #define OPENKNX_SWA_NTC_BETA 3350.0f

    #define SHELLY_BUTTON_GPIO 1
#endif

#ifdef DEVICE_SHELLY_PLUS_1PM_MINI
    // ============================================================================
    // Shelly Plus 1PM Mini - 1 relay, 1 switch input, power metering (BL0942 UART) (ESP32-C3, 4 MB)
    // ============================================================================
    //   GPIO0  - LED (inverted)        GPIO5  - Relay                GPIO7  - BL0942 TX (to ESP RX)
    //   GPIO1  - Button (inverted, pull-up)                          GPIO10 - Switch input SW
    //   GPIO3  - NTC (ADC)             GPIO6  - BL0942 RX (from ESP TX)
    // Source: board init of the Shelly firmware Plus1PMMini 1.7.6 (UART1, matches the ESPHome device page). Not measured on
    // a device. Shelly keeps the partition table at 0x8000 with the Gen2 layout (OpenKNX-Firmware-Loader group gen2c3).
    // ============================================================================
    #define DEVICE_HW_ID 0x2507
    #define HW_INFO_LOGO "HardwareConfig/Others/Shelly/logo.png" // device card picture (<InfoImage>), found like an #include
    #define DEVICE_THIRD_PARTY
    #define DEVICE_ID "SHELLY-PLUS-1PM-MINI"
    #define DEVICE_NAME "Shelly Plus 1PM Mini"
    #define DEVICE_FLASH_SIZE_MB 4
    #define HW_INFO_TEXT "Shelly Plus 1PM Mini: 1 Relais, 1 Schalteingang, Leistungsmessung, Gerätetemperatur. KNX über WLAN."
    #define HW_INFO_URL "https://www.shelly.com"

    #define HW_RELAY_COUNT 1
    #define HW_RELAY_1_GPIO 5
    #define HW_RELAY_1_LABEL "O"
    #define OPENKNX_SWA_CHANNEL_COUNT HW_RELAY_COUNT
    #define OPENKNX_SWA_SET_PINS HW_RELAY_1_GPIO
    #define OPENKNX_SWA_SET_ACTIVE_ON HIGH
    #define OPENKNX_SWA_MONOSTABLE // one pin per relay, active while the relay is on

    #define OPENKNX_BI_GPIO_COUNT 1
    #define OPENKNX_BI_GPIO_PINS 10 // SW
    #define OPENKNX_BI_ONLEVEL HIGH

    #define HW_POWER_METER
    #define OPENKNX_PWR_CHANNEL_COUNT 1 // measuring channels (OFM-PowerSensor), measuring channel n belongs to relay n
    #define OPENKNX_SWA_OVERLOAD_CURRENT 8000 // mA, highest current of the relay (datasheet 8 A), overload protection of the switch actuator
    #define HW_POWER_FREQUENCY // BL0942: line frequency
    #define OPENKNX_PWR_BL0942_UART_RX_PIN 7 // ESP RX
    #define OPENKNX_PWR_BL0942_UART_TX_PIN 6 // ESP TX
    #define OPENKNX_PWR_BL0942_UART Serial1 // 9600 baud, address 0, calibration with the ESPHome defaults

    #define HW_TEMP_SENSOR
    #define OPENKNX_SWA_NTC_PIN 3
    // 10k series resistor, NTC 10k at 25 °C, B 3350 (ESPHome)
    #define OPENKNX_SWA_NTC_SERIES_RESISTOR 10000.0f
    #define OPENKNX_SWA_NTC_NOMINAL_RESISTANCE 10000.0f
    #define OPENKNX_SWA_NTC_NOMINAL_TEMP 25.0f
    #define OPENKNX_SWA_NTC_BETA 3350.0f

    #define SHELLY_BUTTON_GPIO 1
#endif

#ifdef DEVICE_SHELLY_PLUS_PM_MINI
    // ============================================================================
    // Shelly Plus PM Mini - power meter without relay (BL0942 UART), 1 button (ESP32-C3, 4 MB)
    // ============================================================================
    //   GPIO0  - LED (inverted)        GPIO6  - BL0942 RX (from ESP TX)
    //   GPIO1  - Button (inverted, pull-up)                          GPIO7  - BL0942 TX (to ESP RX)
    // Source: board init of the Shelly firmware PlusPMMini 1.7.6 (UART1, matches the ESPHome device page). Not measured on
    // a device. The NTC (GPIO3 on the ESPHome page) is not used: the device temperature belongs to the switch actuator,
    // which this device does not have. Shelly keeps the partition table at 0x8000 with the Gen2 layout
    // (OpenKNX-Firmware-Loader group gen2c3).
    // ============================================================================
    #define DEVICE_HW_ID 0x2508
    #define HW_INFO_LOGO "HardwareConfig/Others/Shelly/logo.png" // device card picture (<InfoImage>), found like an #include
    #define DEVICE_THIRD_PARTY
    #define DEVICE_ID "SHELLY-PLUS-PM-MINI"
    #define DEVICE_NAME "Shelly Plus PM Mini"
    #define DEVICE_FLASH_SIZE_MB 4
    #define HW_INFO_TEXT "Shelly Plus PM Mini: Leistungsmessung ohne Relais, Taste. KNX über WLAN."
    #define HW_INFO_URL "https://www.shelly.com"

    #define HW_RELAY_COUNT 0
    #define OPENKNX_SWA_CHANNEL_COUNT HW_RELAY_COUNT

    #define HW_POWER_METER
    #define OPENKNX_PWR_CHANNEL_COUNT 1 // one measuring channel without relay
    #define HW_POWER_FREQUENCY // BL0942: line frequency
    #define OPENKNX_PWR_BL0942_UART_RX_PIN 7 // ESP RX
    #define OPENKNX_PWR_BL0942_UART_TX_PIN 6 // ESP TX
    #define OPENKNX_PWR_BL0942_UART Serial1 // 9600 baud, address 0, calibration with the ESPHome defaults

    #define SHELLY_BUTTON_GPIO 1
#endif

#ifdef DEVICE_SHELLY_2PM_GEN3
    // ============================================================================
    // Shelly 2PM Gen3 - 2 relays or 1 cover, 2 inputs, ADE7953
    // ============================================================================
    //   GPIO0  - ADE7953 RST           GPIO5  - Relay O1         GPIO10 - Switch input SW2
    //   GPIO1  - ADE7953 IRQ           GPIO6  - I2C SDA          GPIO18 - Switch input SW1 (USB D- on the C3)
    //   GPIO2  - LED (inverted)        GPIO7  - I2C SCL          GPIO19 - Button (USB D+ on the C3)
    //   GPIO3  - Relay O2              GPIO4  - NTC (ADC)
    // Note: the table on the ESPHome page swaps relays and inputs (relay 1 = GPIO3, SW1 = GPIO10). The ESPHome
    //       configurations and the Home Assistant forum use the assignment above (confirmed there: output/input 1 =
    //       ADE7953 channel A), like OAM-Shelly. Not measured on a device.
    // ============================================================================
    #define DEVICE_HW_ID 0x2510
    #define HW_INFO_LOGO "HardwareConfig/Others/Shelly/logo.png" // device card picture (<InfoImage>), found like an #include
    #define DEVICE_THIRD_PARTY
    #define DEVICE_ID "SHELLY-2PM-GEN3"
    #define DEVICE_NAME "Shelly 2PM Gen3"
    #define DEVICE_FLASH_SIZE_MB 8
    #define HW_INFO_TEXT "Shelly 2PM Gen3: 2 Relais oder 1 Jalousie, 2 Schalteingänge, Leistungsmessung, Gerätetemperatur. KNX über WLAN."
    #define HW_INFO_URL "https://www.shelly.com"

    #define HW_RELAY_COUNT 2
    #define HW_RELAY_1_GPIO 5
    #define HW_RELAY_1_LABEL "O1"
    #define HW_RELAY_2_GPIO 3
    #define HW_RELAY_2_LABEL "O2"
    #define OPENKNX_SWA_CHANNEL_COUNT HW_RELAY_COUNT
    #define OPENKNX_SWA_SET_PINS HW_RELAY_1_GPIO, HW_RELAY_2_GPIO
    #define OPENKNX_SWA_SET_ACTIVE_ON HIGH
    #define OPENKNX_SWA_MONOSTABLE // one pin per relay, active while the relay is on

    #define OPENKNX_BI_GPIO_COUNT 2
    #define OPENKNX_BI_GPIO_PINS 18, 10 // SW1, SW2
    #define OPENKNX_BI_ONLEVEL HIGH

    #define HW_POWER_METER
    #define OPENKNX_PWR_CHANNEL_COUNT 2 // measuring channels (OFM-PowerSensor), measuring channel n belongs to relay n
    #define OPENKNX_SWA_OVERLOAD_CURRENT 10000 // mA, highest current of the relay (datasheet 10 A per channel), overload protection of the switch actuator
    #define HW_POWER_FREQUENCY // ADE7953: line frequency
    #define HW_POWER_FACTOR    // ADE7953: power factor
    #define OPENKNX_PWR_ADE7953_SDA_PIN 6
    #define OPENKNX_PWR_ADE7953_SCL_PIN 7
    #define OPENKNX_PWR_ADE7953_IRQ_PIN 1
    #define SHELLY_ADE7953_RST_GPIO 0 // not used (like ESPHome)
    // unlike the Plus 2PM channel A measures O1 and channel B O2
    #define OPENKNX_PWR_ADE7953_CHANNELS 0, 1

    #define HW_TEMP_SENSOR
    #define OPENKNX_SWA_NTC_PIN 4
    // values from the Tasmota discussion (10k series resistor, NTC 10k at 25 °C, B 4000), according to the Home Assistant
    // forum more realistic than the ESPHome values (32k, NTC 10k, B 3350). Not confirmed.
    #define OPENKNX_SWA_NTC_SERIES_RESISTOR 10000.0f
    #define OPENKNX_SWA_NTC_NOMINAL_RESISTANCE 10000.0f
    #define OPENKNX_SWA_NTC_NOMINAL_TEMP 25.0f
    #define OPENKNX_SWA_NTC_BETA 4000.0f

    #define SHELLY_BUTTON_GPIO 19
#endif

#ifdef DEVICE_SHELLY_PLUG_S_GEN3
    // ============================================================================
    // Shelly Plug S MTR Gen3 - plug, 1 relay, power metering (BL0942 UART), RGB ring (WS2812)
    // ============================================================================
    //   GPIO3  - NTC (ADC)             GPIO6  - BL0942 TX (to ESP RX)
    //   GPIO4  - Relay                 GPIO7  - BL0942 RX (from ESP TX)
    //   GPIO5  - LED ring WS2812       GPIO18 - Button (inverted, used as switch input)
    // First flash only over UART (plug has to be opened), no OTA from the stock firmware.
    // ============================================================================
    #define DEVICE_HW_ID 0x2511
    #define HW_INFO_LOGO "HardwareConfig/Others/Shelly/logo.png" // device card picture (<InfoImage>), found like an #include
    #define DEVICE_THIRD_PARTY
    #define DEVICE_ID "SHELLY-PLUG-S-GEN3"
    #define DEVICE_NAME "Shelly Plug S MTR Gen3"
    #define DEVICE_FLASH_SIZE_MB 8
    #define HW_INFO_TEXT "Shelly Plug S MTR Gen3: Zwischenstecker, 1 Relais, Taste als Eingang, Leistungsmessung, Gerätetemperatur, LED-Ring. KNX über WLAN."
    #define HW_INFO_URL "https://www.shelly.com"

    #define HW_RELAY_COUNT 1
    #define HW_RELAY_1_GPIO 4
    #define HW_RELAY_1_LABEL "O1"
    #define OPENKNX_SWA_CHANNEL_COUNT HW_RELAY_COUNT
    #define OPENKNX_SWA_SET_PINS HW_RELAY_1_GPIO
    #define OPENKNX_SWA_SET_ACTIVE_ON HIGH
    #define OPENKNX_SWA_MONOSTABLE // one pin per relay, active while the relay is on

    // the button on the front is the switch input (reachable from outside), not the prog button: no prog button,
    // prog mode via the web interface or the console
    #define OPENKNX_BI_GPIO_COUNT 1
    #define OPENKNX_BI_GPIO_PINS 18 // Taste (inverted, pull-up; USB D- on the C3)
    #define OPENKNX_BI_ONLEVEL LOW

    #define HW_POWER_METER
    #define OPENKNX_PWR_CHANNEL_COUNT 1 // measuring channels (OFM-PowerSensor), measuring channel n belongs to relay n
    #define OPENKNX_SWA_OVERLOAD_CURRENT 12000 // mA, highest current of the relay (datasheet 12 A), overload protection of the switch actuator
    #define HW_POWER_FREQUENCY // BL0942: line frequency
    #define OPENKNX_PWR_BL0942_UART_RX_PIN 6 // ESP RX
    #define OPENKNX_PWR_BL0942_UART_TX_PIN 7 // ESP TX
    #define OPENKNX_PWR_BL0942_UART Serial1 // 9600 baud, address 0, calibration with the ESPHome defaults

    #define HW_TEMP_SENSOR
    #define OPENKNX_SWA_NTC_PIN 3
    // 10k series resistor, NTC 10k at 25 °C, B 3350 (ESPHome)
    #define OPENKNX_SWA_NTC_SERIES_RESISTOR 10000.0f
    #define OPENKNX_SWA_NTC_NOMINAL_RESISTANCE 10000.0f
    #define OPENKNX_SWA_NTC_NOMINAL_TEMP 25.0f
    #define OPENKNX_SWA_NTC_BETA 3350.0f

    #define SHELLY_LED_RING_GPIO 5 // WS2812
    #define SHELLY_LED_RING_COUNT 4
    // status LEDs (OFM-StatusLED): the ring LEDs, each one on its own (WS2812 chain on OPENKNX_SERIALLED_PIN), with the
    // LED ids LED_TYPE_USER (10) + n; the application adds them to the serial LEDs of OGM-Common (LED_INIT())
    #define OPENKNX_SLED_COUNT SHELLY_LED_RING_COUNT
    #define OPENKNX_SLED_IDs 10, 11, 12, 13
    // prog LED = first LED of the ring (OGM-Common serial LED). The colour has to be set, OGM-Common has no default
    // for it (like OGM-HardwareConfig REG1).
    #define OPENKNX_SERIALLED_ENABLE
    #define OPENKNX_SERIALLED_PIN SHELLY_LED_RING_GPIO
    #define OPENKNX_SERIALLED_NUM SHELLY_LED_RING_COUNT
    #define PROG_LED_PIN 0
    #define PROG_LED_COLOR OpenKNX::Led::Color::Red
#endif

#ifdef DEVICE_SHELLY_OUTDOOR_PLUG_S_GEN3
    // ============================================================================
    // Shelly Outdoor Plug S Gen3 - plug, 1 relay, power metering (BL0942 UART), RGB ring (WS2812)
    // ============================================================================
    //   GPIO3  - NTC (ADC)             GPIO6  - BL0942 TX (to ESP RX)
    //   GPIO4  - Relay                 GPIO7  - BL0942 RX (from ESP TX)
    //   GPIO5  - LED ring WS2812       GPIO18 - Button (inverted, used as switch input)
    // Source: board init of the Shelly firmware OutdoorPlugSG3 2.2.0, identical to the one of the Plug S Gen3 (same pins,
    // same BL0942 UART, same LED ring). Not measured on a device; relay current and NTC values taken over from the
    // Plug S Gen3. Partition table like the Plug S Gen3 (OpenKNX-Firmware-Loader group gen3a).
    // ============================================================================
    #define DEVICE_HW_ID 0x251B
    #define HW_INFO_LOGO "HardwareConfig/Others/Shelly/logo.png" // device card picture (<InfoImage>), found like an #include
    #define DEVICE_THIRD_PARTY
    #define DEVICE_ID "SHELLY-OUTDOOR-PLUG-S-GEN3"
    #define DEVICE_NAME "Shelly Outdoor Plug S Gen3"
    #define DEVICE_FLASH_SIZE_MB 8
    #define HW_INFO_TEXT "Shelly Outdoor Plug S Gen3: Zwischenstecker für außen, 1 Relais, Taste als Eingang, Leistungsmessung, Gerätetemperatur, LED-Ring. KNX über WLAN."
    #define HW_INFO_URL "https://www.shelly.com"

    #define HW_RELAY_COUNT 1
    #define HW_RELAY_1_GPIO 4
    #define HW_RELAY_1_LABEL "O1"
    #define OPENKNX_SWA_CHANNEL_COUNT HW_RELAY_COUNT
    #define OPENKNX_SWA_SET_PINS HW_RELAY_1_GPIO
    #define OPENKNX_SWA_SET_ACTIVE_ON HIGH
    #define OPENKNX_SWA_MONOSTABLE // one pin per relay, active while the relay is on

    // the button is the switch input like on the Plug S Gen3: no prog button, prog mode via the web interface or the console
    #define OPENKNX_BI_GPIO_COUNT 1
    #define OPENKNX_BI_GPIO_PINS 18 // Taste (inverted, pull-up; USB D- on the C3)
    #define OPENKNX_BI_ONLEVEL LOW

    #define HW_POWER_METER
    #define OPENKNX_PWR_CHANNEL_COUNT 1 // measuring channels (OFM-PowerSensor), measuring channel n belongs to relay n
    #define OPENKNX_SWA_OVERLOAD_CURRENT 12000 // mA, like the Plug S Gen3 (12 A, not checked for this device)
    #define HW_POWER_FREQUENCY // BL0942: line frequency
    #define OPENKNX_PWR_BL0942_UART_RX_PIN 6 // ESP RX
    #define OPENKNX_PWR_BL0942_UART_TX_PIN 7 // ESP TX
    #define OPENKNX_PWR_BL0942_UART Serial1 // 9600 baud, address 0, calibration with the ESPHome defaults

    #define HW_TEMP_SENSOR
    #define OPENKNX_SWA_NTC_PIN 3
    // 10k series resistor, NTC 10k at 25 °C, B 3350 (like the Plug S Gen3)
    #define OPENKNX_SWA_NTC_SERIES_RESISTOR 10000.0f
    #define OPENKNX_SWA_NTC_NOMINAL_RESISTANCE 10000.0f
    #define OPENKNX_SWA_NTC_NOMINAL_TEMP 25.0f
    #define OPENKNX_SWA_NTC_BETA 3350.0f

    #define SHELLY_LED_RING_GPIO 5 // WS2812
    #define SHELLY_LED_RING_COUNT 4
    // status LEDs and prog LED like the Plug S Gen3
    #define OPENKNX_SLED_COUNT SHELLY_LED_RING_COUNT
    #define OPENKNX_SLED_IDs 10, 11, 12, 13
    #define OPENKNX_SERIALLED_ENABLE
    #define OPENKNX_SERIALLED_PIN SHELLY_LED_RING_GPIO
    #define OPENKNX_SERIALLED_NUM SHELLY_LED_RING_COUNT
    #define PROG_LED_PIN 0
    #define PROG_LED_COLOR OpenKNX::Led::Color::Red
#endif

#ifdef DEVICE_SHELLY_PLUG_M_GEN3
    // ============================================================================
    // Shelly Plug M Gen3 - plug, 1 relay, power metering (BL0942 UART), RGB LED
    // ============================================================================
    //   GPIO0  - Relay                 GPIO4  - BL0942 RX (from ESP TX)   GPIO10 - LED green (inverted)
    //   GPIO1  - NTC (ADC)             GPIO5  - BL0942 TX (to ESP RX)     GPIO18 - LED red (inverted)
    //   GPIO3  - BL0942 CF/ZX (unused) GPIO7  - Button (inverted, used as switch input)   GPIO19 - LED blue (inverted)
    // Source: free-shelly-ota pinouts/PlugMG3.yaml (read from the stock firmware and tested on a plug), confirmed by the
    // board init of the Shelly firmware PlugMG3 2.2.0 (UART1 RX 5 / TX 4, relay 0, button 7, NTC ADC channel 1).
    // Not measured by us. Partition table like the Plug S Gen3 (OpenKNX-Firmware-Loader group gen3a).
    // ============================================================================
    #define DEVICE_HW_ID 0x2519
    #define HW_INFO_LOGO "HardwareConfig/Others/Shelly/logo.png" // device card picture (<InfoImage>), found like an #include
    #define DEVICE_THIRD_PARTY
    #define DEVICE_ID "SHELLY-PLUG-M-GEN3"
    #define DEVICE_NAME "Shelly Plug M Gen3"
    #define DEVICE_FLASH_SIZE_MB 8
    #define HW_INFO_TEXT "Shelly Plug M Gen3: Zwischenstecker, 1 Relais, Taste als Eingang, Leistungsmessung, Gerätetemperatur. KNX über WLAN."
    #define HW_INFO_URL "https://www.shelly.com"

    #define HW_RELAY_COUNT 1
    #define HW_RELAY_1_GPIO 0
    #define HW_RELAY_1_LABEL "O1"
    #define OPENKNX_SWA_CHANNEL_COUNT HW_RELAY_COUNT
    #define OPENKNX_SWA_SET_PINS HW_RELAY_1_GPIO
    #define OPENKNX_SWA_SET_ACTIVE_ON HIGH
    #define OPENKNX_SWA_MONOSTABLE // one pin per relay, active while the relay is on

    // the button is the switch input like on the Plug S Gen3: no prog button, prog mode via the web interface or the console
    #define OPENKNX_BI_GPIO_COUNT 1
    #define OPENKNX_BI_GPIO_PINS 7 // Taste (inverted, pull-up)
    #define OPENKNX_BI_ONLEVEL LOW

    #define HW_POWER_METER
    #define OPENKNX_PWR_CHANNEL_COUNT 1 // measuring channels (OFM-PowerSensor), measuring channel n belongs to relay n
    // no OPENKNX_SWA_OVERLOAD_CURRENT: highest relay current of this device not known
    #define HW_POWER_FREQUENCY // BL0942: line frequency
    #define OPENKNX_PWR_BL0942_UART_RX_PIN 5 // ESP RX
    #define OPENKNX_PWR_BL0942_UART_TX_PIN 4 // ESP TX
    #define OPENKNX_PWR_BL0942_UART Serial1 // 9600 baud, address 0, calibration with the ESPHome defaults

    #define HW_TEMP_SENSOR
    #define OPENKNX_SWA_NTC_PIN 1
    // 10k series resistor, NTC 10k at 25 °C, B 3950 (free-shelly-ota pinout)
    #define OPENKNX_SWA_NTC_SERIES_RESISTOR 10000.0f
    #define OPENKNX_SWA_NTC_NOMINAL_RESISTANCE 10000.0f
    #define OPENKNX_SWA_NTC_NOMINAL_TEMP 25.0f
    #define OPENKNX_SWA_NTC_BETA 3950.0f

    // prog LED = red part of the RGB LED (common anode, set in the common block below); green GPIO10 and blue GPIO19 unused
#endif

#ifdef DEVICE_SHELLY_PLUG_PM_GEN3
    // ============================================================================
    // Shelly Plug PM Gen3 - plug with power metering (BL0942 UART) and RGB ring (WS2812), no relay
    // ============================================================================
    //   GPIO5  - LED ring WS2812       GPIO6  - BL0942 TX (to ESP RX)
    //   GPIO18 - Button (inverted, used as switch input)             GPIO7  - BL0942 RX (from ESP TX)
    // Source: board init of the Shelly firmware PlugPMG3 2.2.0 (UART1 RX 6 / TX 7, button 18, LED ring GPIO5 with 4 LEDs
    // like the Plug S Gen3). The firmware has no Switch component (only PM1), so the plug switches nothing. It also sets
    // up GPIO16 (role unknown, unused here). Not measured on a device. Partition table like the Plug S Gen3
    // (OpenKNX-Firmware-Loader group gen3a).
    // ============================================================================
    #define DEVICE_HW_ID 0x251A
    #define HW_INFO_LOGO "HardwareConfig/Others/Shelly/logo.png" // device card picture (<InfoImage>), found like an #include
    #define DEVICE_THIRD_PARTY
    #define DEVICE_ID "SHELLY-PLUG-PM-GEN3"
    #define DEVICE_NAME "Shelly Plug PM Gen3"
    #define DEVICE_FLASH_SIZE_MB 8
    #define HW_INFO_TEXT "Shelly Plug PM Gen3: Zwischenstecker mit Leistungsmessung ohne Relais, Taste als Eingang, LED-Ring. KNX über WLAN."
    #define HW_INFO_URL "https://www.shelly.com"

    #define HW_RELAY_COUNT 0
    #define OPENKNX_SWA_CHANNEL_COUNT HW_RELAY_COUNT

    // the button is the switch input like on the Plug S Gen3: no prog button, prog mode via the web interface or the console
    #define OPENKNX_BI_GPIO_COUNT 1
    #define OPENKNX_BI_GPIO_PINS 18 // Taste (inverted, pull-up; USB D- on the C3)
    #define OPENKNX_BI_ONLEVEL LOW

    #define HW_POWER_METER
    #define OPENKNX_PWR_CHANNEL_COUNT 1 // one measuring channel without relay
    #define HW_POWER_FREQUENCY // BL0942: line frequency
    #define OPENKNX_PWR_BL0942_UART_RX_PIN 6 // ESP RX
    #define OPENKNX_PWR_BL0942_UART_TX_PIN 7 // ESP TX
    #define OPENKNX_PWR_BL0942_UART Serial1 // 9600 baud, address 0, calibration with the ESPHome defaults

    #define SHELLY_LED_RING_GPIO 5 // WS2812
    #define SHELLY_LED_RING_COUNT 4
    // status LEDs and prog LED like the Plug S Gen3
    #define OPENKNX_SLED_COUNT SHELLY_LED_RING_COUNT
    #define OPENKNX_SLED_IDs 10, 11, 12, 13
    #define OPENKNX_SERIALLED_ENABLE
    #define OPENKNX_SERIALLED_PIN SHELLY_LED_RING_GPIO
    #define OPENKNX_SERIALLED_NUM SHELLY_LED_RING_COUNT
    #define PROG_LED_PIN 0
    #define PROG_LED_COLOR OpenKNX::Led::Color::Red
#endif

#ifdef DEVICE_SHELLY_1PM_MINI_GEN3
    // ============================================================================
    // Shelly 1PM Mini Gen3 - 1 relay, 1 switch input, power metering (BL0942 UART)
    // ============================================================================
    //   GPIO0  - LED (inverted)        GPIO5  - Relay            GPIO10 - Switch input
    //   GPIO1  - Button (inverted, pull-up)                      GPIO6  - BL0942 RX (from ESP TX)
    //   GPIO3  - NTC (ADC)             GPIO7  - BL0942 TX (to ESP RX, pull-up)
    // Note: the BL0942 UART pins are the other way round than on the Plug S Gen3 (ESPHome: tx_pin GPIO6, rx_pin GPIO7).
    // Shelly keeps the partition table of this device at 0xf000 (OpenKNX-Firmware-Loader group gen3b).
    // ============================================================================
    #define DEVICE_HW_ID 0x2512
    #define HW_INFO_LOGO "HardwareConfig/Others/Shelly/logo.png" // device card picture (<InfoImage>), found like an #include
    #define DEVICE_THIRD_PARTY
    #define DEVICE_ID "SHELLY-1PM-MINI-GEN3"
    #define DEVICE_NAME "Shelly 1PM Mini Gen3"
    #define DEVICE_FLASH_SIZE_MB 8
    #define HW_INFO_TEXT "Shelly 1PM Mini Gen3: 1 Relais, 1 Schalteingang, Leistungsmessung, Gerätetemperatur. KNX über WLAN."
    #define HW_INFO_URL "https://www.shelly.com"

    #define HW_RELAY_COUNT 1
    #define HW_RELAY_1_GPIO 5
    #define HW_RELAY_1_LABEL "O1"
    #define OPENKNX_SWA_CHANNEL_COUNT HW_RELAY_COUNT
    #define OPENKNX_SWA_SET_PINS HW_RELAY_1_GPIO
    #define OPENKNX_SWA_SET_ACTIVE_ON HIGH
    #define OPENKNX_SWA_MONOSTABLE // one pin per relay, active while the relay is on

    #define OPENKNX_BI_GPIO_COUNT 1
    #define OPENKNX_BI_GPIO_PINS 10 // SW
    #define OPENKNX_BI_ONLEVEL HIGH

    #define HW_POWER_METER
    #define OPENKNX_PWR_CHANNEL_COUNT 1 // measuring channels (OFM-PowerSensor), measuring channel n belongs to relay n
    #define OPENKNX_SWA_OVERLOAD_CURRENT 8000 // mA, highest current of the relay (datasheet 8 A), overload protection of the switch actuator
    #define HW_POWER_FREQUENCY // BL0942: line frequency
    #define OPENKNX_PWR_BL0942_UART_RX_PIN 7 // ESP RX (pull-up)
    #define OPENKNX_PWR_BL0942_UART_TX_PIN 6 // ESP TX
    #define OPENKNX_PWR_BL0942_UART Serial1 // 9600 baud, address 0, calibration with the ESPHome defaults

    #define HW_TEMP_SENSOR
    #define OPENKNX_SWA_NTC_PIN 3
    // 10k series resistor, NTC 10k at 25 °C, B 3350 (ESPHome device page; the free-shelly-ota notes name B 3950)
    #define OPENKNX_SWA_NTC_SERIES_RESISTOR 10000.0f
    #define OPENKNX_SWA_NTC_NOMINAL_RESISTANCE 10000.0f
    #define OPENKNX_SWA_NTC_NOMINAL_TEMP 25.0f
    #define OPENKNX_SWA_NTC_BETA 3350.0f

    #define SHELLY_BUTTON_GPIO 1
#endif

#ifdef DEVICE_SHELLY_PM_MINI_GEN3
    // ============================================================================
    // Shelly PM Mini Gen3 - power meter without relay (BL0942 UART), 1 button
    // ============================================================================
    //   GPIO0  - LED (inverted)        GPIO6  - BL0942 RX (from ESP TX)
    //   GPIO1  - Button (inverted, pull-up)
    //   GPIO3  - NTC (ADC)             GPIO7  - BL0942 TX (to ESP RX, pull-up)
    // Source: ESPHome device page shelly-pm-mini-gen3 (UART 9600 baud, tx_pin GPIO6, rx_pin GPIO7, like the 1PM Mini Gen3).
    // The NTC (GPIO3, 10k/10k/B 3350 on the ESPHome page) is not used: the device temperature belongs to the switch actuator,
    // which this device does not have.
    // Shelly keeps the partition table of this device at 0xf000 like the 1PM Mini Gen3 (to be checked, OpenKNX-Firmware-Loader).
    // ============================================================================
    #define DEVICE_HW_ID 0x2514
    #define HW_INFO_LOGO "HardwareConfig/Others/Shelly/logo.png" // device card picture (<InfoImage>), found like an #include
    #define DEVICE_THIRD_PARTY
    #define DEVICE_ID "SHELLY-PM-MINI-GEN3"
    #define DEVICE_NAME "Shelly PM Mini Gen3"
    #define DEVICE_FLASH_SIZE_MB 8
    #define HW_INFO_TEXT "Shelly PM Mini Gen3: Leistungsmessung ohne Relais, Taste. KNX über WLAN."
    #define HW_INFO_URL "https://www.shelly.com"

    #define HW_RELAY_COUNT 0
    #define OPENKNX_SWA_CHANNEL_COUNT HW_RELAY_COUNT

    #define HW_POWER_METER
    #define OPENKNX_PWR_CHANNEL_COUNT 1 // one measuring channel without relay
    #define HW_POWER_FREQUENCY // BL0942: line frequency
    #define OPENKNX_PWR_BL0942_UART_RX_PIN 7 // ESP RX (pull-up)
    #define OPENKNX_PWR_BL0942_UART_TX_PIN 6 // ESP TX
    #define OPENKNX_PWR_BL0942_UART Serial1 // 9600 baud, address 0, calibration with the ESPHome defaults

    #define SHELLY_BUTTON_GPIO 1
#endif

#ifdef DEVICE_SHELLY_1PM_GEN3
    // ============================================================================
    // Shelly 1PM Gen3 - 1 relay, 1 switch input, power metering (BL0942 UART)
    // ============================================================================
    //   GPIO0  - LED (inverted)        GPIO4  - Relay            GPIO10 - Switch input
    //   GPIO1  - Button (inverted, pull-up)                      GPIO6  - BL0942 RX (from ESP TX)
    //   GPIO3  - NTC (ADC)             GPIO7  - BL0942 TX (to ESP RX, pull-up)
    // Source: ESPHome device page shelly-1pm-gen3 (ESP-Shelly-C38F; UART 9600 baud, tx_pin GPIO6, rx_pin GPIO7; NTC
    // 10k/10k/B 3350). Same pins as the 1PM Gen4. The ESPHome page names GPIO0 as LED without configuring it and sets no
    // inversion for the button: both taken like the 1PM Mini Gen3 (inverted), not measured on a device.
    // Shelly keeps the partition table at 0xf000 (OpenKNX-Firmware-Loader group gen3b).
    // ============================================================================
    #define DEVICE_HW_ID 0x2515
    #define HW_INFO_LOGO "HardwareConfig/Others/Shelly/logo.png" // device card picture (<InfoImage>), found like an #include
    #define DEVICE_THIRD_PARTY
    #define DEVICE_ID "SHELLY-1PM-GEN3"
    #define DEVICE_NAME "Shelly 1PM Gen3"
    #define DEVICE_FLASH_SIZE_MB 8
    #define HW_INFO_TEXT "Shelly 1PM Gen3: 1 Relais, 1 Schalteingang, Leistungsmessung, Gerätetemperatur. KNX über WLAN."
    #define HW_INFO_URL "https://www.shelly.com"

    #define HW_RELAY_COUNT 1
    #define HW_RELAY_1_GPIO 4
    #define HW_RELAY_1_LABEL "O1"
    #define OPENKNX_SWA_CHANNEL_COUNT HW_RELAY_COUNT
    #define OPENKNX_SWA_SET_PINS HW_RELAY_1_GPIO
    #define OPENKNX_SWA_SET_ACTIVE_ON HIGH
    #define OPENKNX_SWA_MONOSTABLE // one pin per relay, active while the relay is on

    #define OPENKNX_BI_GPIO_COUNT 1
    #define OPENKNX_BI_GPIO_PINS 10 // SW
    #define OPENKNX_BI_ONLEVEL HIGH

    #define HW_POWER_METER
    #define OPENKNX_PWR_CHANNEL_COUNT 1 // measuring channels (OFM-PowerSensor), measuring channel n belongs to relay n
    #define OPENKNX_SWA_OVERLOAD_CURRENT 16000 // mA, highest current of the relay (datasheet 16 A), overload protection of the switch actuator
    #define HW_POWER_FREQUENCY // BL0942: line frequency
    #define OPENKNX_PWR_BL0942_UART_RX_PIN 7 // ESP RX (pull-up)
    #define OPENKNX_PWR_BL0942_UART_TX_PIN 6 // ESP TX
    #define OPENKNX_PWR_BL0942_UART Serial1 // 9600 baud, address 0, calibration with the ESPHome defaults

    #define HW_TEMP_SENSOR
    #define OPENKNX_SWA_NTC_PIN 3
    // 10k series resistor, NTC 10k at 25 °C, B 3350 (ESPHome device page)
    #define OPENKNX_SWA_NTC_SERIES_RESISTOR 10000.0f
    #define OPENKNX_SWA_NTC_NOMINAL_RESISTANCE 10000.0f
    #define OPENKNX_SWA_NTC_NOMINAL_TEMP 25.0f
    #define OPENKNX_SWA_NTC_BETA 3350.0f

    #define SHELLY_BUTTON_GPIO 1
#endif

#ifdef DEVICE_SHELLY_1_MINI_GEN3
    // ============================================================================
    // Shelly 1 Mini Gen3 - 1 relay, 1 switch input, no power metering
    // ============================================================================
    //   GPIO0  - LED (inverted)        GPIO7  - Relay
    //   GPIO1  - Button (inverted, pull-up)                      GPIO10 - Switch input
    //   GPIO3  - NTC (ADC)
    // Source: ESPHome device page shelly-1-mini-gen3 (NTC 10k/10k/B 3350).
    // Shelly keeps the partition table at 0xf000 (OpenKNX-Firmware-Loader group gen3b).
    // ============================================================================
    #define DEVICE_HW_ID 0x2516
    #define HW_INFO_LOGO "HardwareConfig/Others/Shelly/logo.png" // device card picture (<InfoImage>), found like an #include
    #define DEVICE_THIRD_PARTY
    #define DEVICE_ID "SHELLY-1-MINI-GEN3"
    #define DEVICE_NAME "Shelly 1 Mini Gen3"
    #define DEVICE_FLASH_SIZE_MB 8
    #define HW_INFO_TEXT "Shelly 1 Mini Gen3: 1 Relais, 1 Schalteingang, Gerätetemperatur. KNX über WLAN."
    #define HW_INFO_URL "https://www.shelly.com"

    #define HW_RELAY_COUNT 1
    #define HW_RELAY_1_GPIO 7
    #define HW_RELAY_1_LABEL "O1"
    #define OPENKNX_SWA_CHANNEL_COUNT HW_RELAY_COUNT
    #define OPENKNX_SWA_SET_PINS HW_RELAY_1_GPIO
    #define OPENKNX_SWA_SET_ACTIVE_ON HIGH
    #define OPENKNX_SWA_MONOSTABLE // one pin per relay, active while the relay is on

    #define OPENKNX_BI_GPIO_COUNT 1
    #define OPENKNX_BI_GPIO_PINS 10 // SW
    #define OPENKNX_BI_ONLEVEL HIGH

    #define HW_TEMP_SENSOR
    #define OPENKNX_SWA_NTC_PIN 3
    // 10k series resistor, NTC 10k at 25 °C, B 3350 (ESPHome device page)
    #define OPENKNX_SWA_NTC_SERIES_RESISTOR 10000.0f
    #define OPENKNX_SWA_NTC_NOMINAL_RESISTANCE 10000.0f
    #define OPENKNX_SWA_NTC_NOMINAL_TEMP 25.0f
    #define OPENKNX_SWA_NTC_BETA 3350.0f

    #define SHELLY_BUTTON_GPIO 1
#endif

#ifdef DEVICE_SHELLY_1_GEN3
    // ============================================================================
    // Shelly 1 Gen3 - 1 relay (potential-free), 1 switch input, no power metering
    // ============================================================================
    //   GPIO3  - NTC (ADC)             GPIO4  - Button (inverted, pull-up)
    //   GPIO5  - Relay                 GPIO10 - Switch input     GPIO19 - LED (inverted)
    // Source: board init of the Shelly firmware S1G3 2.2.0 (relay 5, input 10, NTC ADC channel 3, button 4, LED 19) and the
    // Home Assistant community threads "Shelly 1 gen3 pinout?" and "Shelly 1 Gen3 - Relay will not work" (relay GPIO5 and
    // button GPIO4 confirmed on devices; NTC 10k/10k/B 3350). Not checked on a device here.
    // Shelly keeps the partition table at 0xf000 (OpenKNX-Firmware-Loader group gen3b).
    // ============================================================================
    #define DEVICE_HW_ID 0x2518
    #define HW_INFO_LOGO "HardwareConfig/Others/Shelly/logo.png" // device card picture (<InfoImage>), found like an #include
    #define DEVICE_THIRD_PARTY
    #define DEVICE_ID "SHELLY-1-GEN3"
    #define DEVICE_NAME "Shelly 1 Gen3"
    #define DEVICE_FLASH_SIZE_MB 8
    #define HW_INFO_TEXT "Shelly 1 Gen3: 1 Relais (potentialfrei), 1 Schalteingang, Gerätetemperatur. KNX über WLAN."
    #define HW_INFO_URL "https://www.shelly.com"

    #define HW_RELAY_COUNT 1
    #define HW_RELAY_1_GPIO 5
    #define HW_RELAY_1_LABEL "O1"
    #define OPENKNX_SWA_CHANNEL_COUNT HW_RELAY_COUNT
    #define OPENKNX_SWA_SET_PINS HW_RELAY_1_GPIO
    #define OPENKNX_SWA_SET_ACTIVE_ON HIGH
    #define OPENKNX_SWA_MONOSTABLE // one pin per relay, active while the relay is on

    #define OPENKNX_BI_GPIO_COUNT 1
    #define OPENKNX_BI_GPIO_PINS 10 // SW
    #define OPENKNX_BI_ONLEVEL HIGH

    #define HW_TEMP_SENSOR
    #define OPENKNX_SWA_NTC_PIN 3
    // 10k series resistor, NTC 10k at 25 °C, B 3350 (community config, like the 1 Mini Gen3)
    #define OPENKNX_SWA_NTC_SERIES_RESISTOR 10000.0f
    #define OPENKNX_SWA_NTC_NOMINAL_RESISTANCE 10000.0f
    #define OPENKNX_SWA_NTC_NOMINAL_TEMP 25.0f
    #define OPENKNX_SWA_NTC_BETA 3350.0f

    #define SHELLY_BUTTON_GPIO 4
#endif

#ifdef DEVICE_SHELLY_I4_GEN3
    // ============================================================================
    // Shelly i4 Gen3 - 4 switch inputs, no relay
    // ============================================================================
    //   GPIO3  - NTC (ADC, not used)   GPIO6  - Switch input SW3     GPIO10 - Switch input SW1
    //   GPIO4  - Button (inverted, pull-up)                          GPIO9  - LED (inverted, strapping pin)
    //   GPIO5  - Switch input SW4      GPIO7  - Switch input SW2
    // Source: ESPHome device page shelly-i4-gen3. The NTC is not used: the device temperature belongs to the switch
    // actuator, which this device does not have.
    // Shelly keeps the partition table at 0xf000 (OpenKNX-Firmware-Loader group gen3b).
    // ============================================================================
    #define DEVICE_HW_ID 0x2517
    #define HW_INFO_LOGO "HardwareConfig/Others/Shelly/logo.png" // device card picture (<InfoImage>), found like an #include
    #define DEVICE_THIRD_PARTY
    #define DEVICE_ID "SHELLY-I4-GEN3"
    #define DEVICE_NAME "Shelly i4 Gen3"
    #define DEVICE_FLASH_SIZE_MB 8
    #define HW_INFO_TEXT "Shelly i4 Gen3: 4 Schalteingänge, kein Relais. KNX über WLAN."
    #define HW_INFO_URL "https://www.shelly.com"

    #define HW_RELAY_COUNT 0
    #define OPENKNX_SWA_CHANNEL_COUNT HW_RELAY_COUNT

    #define OPENKNX_BI_GPIO_COUNT 4
    #define OPENKNX_BI_GPIO_PINS 10, 7, 6, 5 // SW1, SW2, SW3, SW4
    #define OPENKNX_BI_ONLEVEL HIGH

    #define SHELLY_NTC_GPIO 3
    #define SHELLY_BUTTON_GPIO 4
#endif

#ifdef DEVICE_SHELLY_MULTICOLOR_BULB_GEN3
    // ============================================================================
    // Shelly Multicolor Bulb E27 Gen3 (S3BL-C010007AEU) - LED lamp RGB + warm white, KP18068 LED driver
    // ============================================================================
    //   GPIO4  - KP18068 SDA           GPIO5  - KP18068 SCL      (Shelly: I2C at 100 kHz, address byte 0xE0)
    //   KP18068 outputs: OUT1 blue, OUT2 red, OUT3 green, OUT4 warm white, OUT5 always the same value as OUT4
    //   Current codes of the stock firmware: RGB 5 (9 mA), white 11 (27.5 mA), analog dimming, chopping 4 kHz.
    //   Colour temperatures 2700-6500 K: the stock firmware mixes red, green and blue into the one warm white LED (table in
    //   free-shelly-ota docs / oxynatOr esphome-configs, multicolor-bulb-v3.md). No button, no LED, no NTC (the stock
    //   firmware protects against over-temperature with the chip sensor), no power metering chip (Shelly estimates the power).
    // Source: free-shelly-ota device page RGBCCTBulbG3 and oxynatOr/esphome-configs (tested on a bulb with ESPHome).
    // Shelly keeps the partition table of this device at 0x10000 (OpenKNX-Firmware-Loader group gen3a).
    // ============================================================================
    #define DEVICE_HW_ID 0x2513
    #define HW_INFO_LOGO "HardwareConfig/Others/Shelly/logo.png" // device card picture (<InfoImage>), found like an #include
    #define DEVICE_THIRD_PARTY
    #define DEVICE_ID "SHELLY-MULTICOLOR-BULB-GEN3"
    #define DEVICE_NAME "Shelly Multicolor Bulb E27 Gen3"
    #define DEVICE_FLASH_SIZE_MB 8
    #define HW_INFO_TEXT "Shelly Multicolor Bulb E27 Gen3: LED-Leuchtmittel RGB und Warmweiß, keine Taste. KNX über WLAN."
    #define HW_INFO_URL "https://www.shelly.com"

    #define HW_RELAY_COUNT 0
    #define OPENKNX_SWA_CHANNEL_COUNT HW_RELAY_COUNT

    // LED dimmer (OFM-LedModule) with the KP18068 driver: 4 hardware channels R, G, B, W (the application assigns them to
    // one RGBW light). Outputs per hardware channel as bit mask (bit 0 = OUT1): R = OUT2, G = OUT3, B = OUT1,
    // W = OUT4 + OUT5 (both always the same value, one warm white LED).
    #define LEDMODULE_DIMMER_KP18068
    #define LEDMODULE_MAX_LIGHT_CHANNELS 4
    #define LEDMODULE_KP18068_SDA_PIN 4
    #define LEDMODULE_KP18068_SCL_PIN 5
    #define LEDMODULE_KP18068_OUTPUTS 0x02, 0x04, 0x01, 0x18
    // currents and dimming like the stock firmware: RGB code 5 (9 mA), white code 11 (27.5 mA), analog dimming, 4 kHz
    #define LEDMODULE_KP18068_RGB_CURRENT 5
    #define LEDMODULE_KP18068_CW_CURRENT 11
    #define LEDMODULE_KP18068_RGB_CHOP 0
    #define LEDMODULE_KP18068_CHOP_FREQUENCY 0
    // colour temperatures 2700-6500 K like the stock firmware: its table {kelvin, R, G, B, W} (10 bit), linear between the
    // points; RGB colours with its white balance (R 0.856, G 0.701, B 0.749)
    #define LEDMODULE_RGBW_CT_TABLE {2700, {0, 0, 0, 1023}}, {3000, {325, 314, 86, 635}}, {3500, {314, 373, 112, 483}}, \
                                    {4000, {361, 511, 182, 451}}, {4500, {100, 600, 220, 494}}, {5000, {17, 650, 240, 490}}, \
                                    {5700, {0, 662, 267, 441}}, {6000, {0, 659, 325, 426}}, {6500, {0, 659, 366, 425}}
    #define LEDMODULE_RGBW_CT_TABLE_MAX 1023
    #define LEDMODULE_RGBW_RGB_GAINS 0.856f, 0.701f, 0.749f

    // no button and no LED: no automatic LED configuration (programming mode via web interface or console)
    #define OPENKNX_LED_NO_AUTOCONF
#endif

#pragma endregion

#pragma region "Shelly Gen4 (ESP32-C6, 8 MB flash)"

#ifdef DEVICE_SHELLY_1_GEN4
    // ============================================================================
    // Shelly 1 Gen4 - 1 relay (potential-free), 1 switch input, no power metering
    // ============================================================================
    //   GPIO0  - LED (inverted)        GPIO5  - Relay
    //   GPIO4  - Button (inverted, pull-up)                      GPIO10 - Switch input
    // Source: ESPHome device page shelly-1-gen4. No NTC (ESPHome uses the internal sensor of the chip, which the switch
    // actuator does not read: no device temperature).
    // Shelly keeps the partition table at 0x10000 (OpenKNX-Firmware-Loader group gen4a).
    // ============================================================================
    #define DEVICE_HW_ID 0x2520
    #define HW_INFO_LOGO "HardwareConfig/Others/Shelly/logo.png" // device card picture (<InfoImage>), found like an #include
    #define DEVICE_THIRD_PARTY
    #define DEVICE_ID "SHELLY-1-GEN4"
    #define DEVICE_NAME "Shelly 1 Gen4"
    #define DEVICE_FLASH_SIZE_MB 8
    #define HW_INFO_TEXT "Shelly 1 Gen4: 1 Relais (potentialfrei), 1 Schalteingang. KNX über WLAN."
    #define HW_INFO_URL "https://www.shelly.com"

    #define HW_RELAY_COUNT 1
    #define HW_RELAY_1_GPIO 5
    #define HW_RELAY_1_LABEL "O1"
    #define OPENKNX_SWA_CHANNEL_COUNT HW_RELAY_COUNT
    #define OPENKNX_SWA_SET_PINS HW_RELAY_1_GPIO
    #define OPENKNX_SWA_SET_ACTIVE_ON HIGH
    #define OPENKNX_SWA_MONOSTABLE // one pin per relay, active while the relay is on

    #define OPENKNX_BI_GPIO_COUNT 1
    #define OPENKNX_BI_GPIO_PINS 10 // SW
    #define OPENKNX_BI_ONLEVEL HIGH

    #define SHELLY_BUTTON_GPIO 4
#endif

#ifdef DEVICE_SHELLY_1PM_GEN4
    // ============================================================================
    // Shelly 1PM Gen4 - 1 relay, 1 switch input, power metering (BL0942 UART)
    // ============================================================================
    //   GPIO0  - LED (inverted)        GPIO6  - BL0942 RX (from ESP TX)    GPIO12 - Add-On digital in
    //   GPIO1  - Button (inverted, pull-up)                                GPIO16 - Add-On data in
    //   GPIO3  - NTC (ADC)             GPIO7  - BL0942 TX (to ESP RX, pull-up)  GPIO17 - Add-On analog in
    //   GPIO4  - Relay                 GPIO9  - Add-On data out            GPIO10 - Switch input
    // Source: ESPHome device page shelly-1pm-gen-4 (UART 9600 baud, tx_pin GPIO6, rx_pin GPIO7 like the 1PM Mini Gen3).
    // Shelly keeps the partition table at 0x10000 (OpenKNX-Firmware-Loader group gen4a).
    // ============================================================================
    #define DEVICE_HW_ID 0x2521
    #define HW_INFO_LOGO "HardwareConfig/Others/Shelly/logo.png" // device card picture (<InfoImage>), found like an #include
    #define DEVICE_THIRD_PARTY
    #define DEVICE_ID "SHELLY-1PM-GEN4"
    #define DEVICE_NAME "Shelly 1PM Gen4"
    #define DEVICE_FLASH_SIZE_MB 8
    #define HW_INFO_TEXT "Shelly 1PM Gen4: 1 Relais, 1 Schalteingang, Leistungsmessung, Gerätetemperatur. KNX über WLAN."
    #define HW_INFO_URL "https://www.shelly.com"

    #define HW_RELAY_COUNT 1
    #define HW_RELAY_1_GPIO 4
    #define HW_RELAY_1_LABEL "O1"
    #define OPENKNX_SWA_CHANNEL_COUNT HW_RELAY_COUNT
    #define OPENKNX_SWA_SET_PINS HW_RELAY_1_GPIO
    #define OPENKNX_SWA_SET_ACTIVE_ON HIGH
    #define OPENKNX_SWA_MONOSTABLE // one pin per relay, active while the relay is on

    #define OPENKNX_BI_GPIO_COUNT 1
    #define OPENKNX_BI_GPIO_PINS 10 // SW
    #define OPENKNX_BI_ONLEVEL HIGH

    #define HW_POWER_METER
    #define OPENKNX_PWR_CHANNEL_COUNT 1 // measuring channels (OFM-PowerSensor), measuring channel n belongs to relay n
    #define OPENKNX_SWA_OVERLOAD_CURRENT 16000 // mA, highest current of the relay (datasheet 16 A), overload protection of the switch actuator
    #define HW_POWER_FREQUENCY // BL0942: line frequency
    #define OPENKNX_PWR_BL0942_UART_RX_PIN 7 // ESP RX (pull-up)
    #define OPENKNX_PWR_BL0942_UART_TX_PIN 6 // ESP TX
    #define OPENKNX_PWR_BL0942_UART Serial1 // 9600 baud, address 0, calibration with the ESPHome defaults

    #define HW_TEMP_SENSOR
    #define OPENKNX_SWA_NTC_PIN 3
    // 10k series resistor, NTC 10k at 25 °C, B 3350 (ESPHome device page, "rough estimate")
    #define OPENKNX_SWA_NTC_SERIES_RESISTOR 10000.0f
    #define OPENKNX_SWA_NTC_NOMINAL_RESISTANCE 10000.0f
    #define OPENKNX_SWA_NTC_NOMINAL_TEMP 25.0f
    #define OPENKNX_SWA_NTC_BETA 3350.0f

    #define SHELLY_BUTTON_GPIO 1
    #define SHELLY_ADDON_DIGITAL_GPIO 12
    #define SHELLY_ADDON_DATA_IN_GPIO 16
    #define SHELLY_ADDON_DATA_OUT_GPIO 9
    #define SHELLY_ADDON_ANALOG_GPIO 17
#endif

#ifdef DEVICE_SHELLY_2PM_GEN4
    // ============================================================================
    // Shelly 2PM Gen4 - 2 relays or 1 cover, 2 inputs, ADE7953
    // ============================================================================
    //   GPIO0  - LED (inverted)        GPIO6  - I2C SDA          GPIO11 - Switch input SW1
    //   GPIO3  - Relay O2              GPIO7  - I2C SCL          GPIO12 - Button
    //   GPIO4  - NTC (ADC)             GPIO10 - Switch input SW2 GPIO19 - ADE7953 IRQ
    //   GPIO5  - Relay O1
    // Sources (checked 2026-12-11): ESPHome device page shelly-plus-2pm-gen-4 (YAML) and Tasmota template
    // shelly_2PM_gen4 agree on relays GPIO5/GPIO3, inputs GPIO11/GPIO10, I2C GPIO6/GPIO7 and the NTC on GPIO4
    // (10k/10k/B 3350). The pin table of the ESPHome page swaps relays and inputs and names GPIO33 as IRQ (the C6 has no
    // GPIO33): its YAML is taken (IRQ GPIO19, current A = O1, current B = O2).
    // Not resolved, the two sources disagree: ESPHome has the LED on GPIO0 and the button on GPIO12; Tasmota has the LED on
    // GPIO2, GPIO12 unused and the ADE7953 reset on GPIO0 (and GPIO29). Taken from ESPHome, check on a device (if GPIO0 is
    // the reset, the prog LED holds the ADE7953 in reset while it is on).
    // Shelly keeps the partition table at 0x10000 (OpenKNX-Firmware-Loader group gen4a).
    // ============================================================================
    #define DEVICE_HW_ID 0x2522
    #define HW_INFO_LOGO "HardwareConfig/Others/Shelly/logo.png" // device card picture (<InfoImage>), found like an #include
    #define DEVICE_THIRD_PARTY
    #define DEVICE_ID "SHELLY-2PM-GEN4"
    #define DEVICE_NAME "Shelly 2PM Gen4"
    #define DEVICE_FLASH_SIZE_MB 8
    #define HW_INFO_TEXT "Shelly 2PM Gen4: 2 Relais oder 1 Jalousie, 2 Schalteingänge, Leistungsmessung, Gerätetemperatur. KNX über WLAN."
    #define HW_INFO_URL "https://www.shelly.com"

    #define HW_RELAY_COUNT 2
    #define HW_RELAY_1_GPIO 5
    #define HW_RELAY_1_LABEL "O1"
    #define HW_RELAY_2_GPIO 3
    #define HW_RELAY_2_LABEL "O2"
    #define OPENKNX_SWA_CHANNEL_COUNT HW_RELAY_COUNT
    #define OPENKNX_SWA_SET_PINS HW_RELAY_1_GPIO, HW_RELAY_2_GPIO
    #define OPENKNX_SWA_SET_ACTIVE_ON HIGH
    #define OPENKNX_SWA_MONOSTABLE // one pin per relay, active while the relay is on

    #define OPENKNX_BI_GPIO_COUNT 2
    #define OPENKNX_BI_GPIO_PINS 11, 10 // SW1, SW2
    #define OPENKNX_BI_ONLEVEL HIGH

    #define HW_POWER_METER
    #define OPENKNX_PWR_CHANNEL_COUNT 2 // measuring channels (OFM-PowerSensor), measuring channel n belongs to relay n
    #define OPENKNX_SWA_OVERLOAD_CURRENT 10000 // mA, highest current of the relay (datasheet 10 A per channel), overload protection of the switch actuator
    #define HW_POWER_FREQUENCY // ADE7953: line frequency
    #define HW_POWER_FACTOR    // ADE7953: power factor
    #define OPENKNX_PWR_ADE7953_SDA_PIN 6
    #define OPENKNX_PWR_ADE7953_SCL_PIN 7
    #define OPENKNX_PWR_ADE7953_IRQ_PIN 19
    #define OPENKNX_PWR_ADE7953_CHANNELS 0, 1 // current A = O1, current B = O2 (ESPHome YAML)

    #define HW_TEMP_SENSOR
    #define OPENKNX_SWA_NTC_PIN 4
    // 10k series resistor, NTC 10k at 25 °C, B 3350 (ESPHome YAML; Tasmota AdcParam1 2,10000,10000,3350)
    #define OPENKNX_SWA_NTC_SERIES_RESISTOR 10000.0f
    #define OPENKNX_SWA_NTC_NOMINAL_RESISTANCE 10000.0f
    #define OPENKNX_SWA_NTC_NOMINAL_TEMP 25.0f
    #define OPENKNX_SWA_NTC_BETA 3350.0f

    #define SHELLY_BUTTON_GPIO 12
#endif

#ifdef DEVICE_SHELLY_1_MINI_GEN4
    // ============================================================================
    // Shelly 1 Mini Gen4 - 1 relay (potential-free), 1 switch input, no power metering
    // ============================================================================
    //   GPIO4  - NTC (ADC)             GPIO10 - Relay            GPIO22 - Button (inverted, pull-up)
    //   GPIO5  - LED (inverted)        GPIO12 - Switch input
    // Source: GPIO map of automatous-io/shelly-1-gen4-matter-thread (docs/GPIO.md, hardware revision v0.1.2). The only
    // source found, not on the ESPHome device pages. Button GPIO22 and LED GPIO5 (active low) as in the firmware of the
    // EM Mini Gen4, which uses the same module. NTC values assumed like the other Gen4 devices (10k/10k/B 3350).
    // Not checked on a device.
    // Shelly keeps the partition table at 0x10000 (OpenKNX-Firmware-Loader group gen4a).
    // ============================================================================
    #define DEVICE_HW_ID 0x2524
    #define HW_INFO_LOGO "HardwareConfig/Others/Shelly/logo.png" // device card picture (<InfoImage>), found like an #include
    #define DEVICE_THIRD_PARTY
    #define DEVICE_ID "SHELLY-1-MINI-GEN4"
    #define DEVICE_NAME "Shelly 1 Mini Gen4"
    #define DEVICE_FLASH_SIZE_MB 8
    #define HW_INFO_TEXT "Shelly 1 Mini Gen4: 1 Relais (potentialfrei), 1 Schalteingang, Gerätetemperatur. KNX über WLAN."
    #define HW_INFO_URL "https://www.shelly.com"

    #define HW_RELAY_COUNT 1
    #define HW_RELAY_1_GPIO 10
    #define HW_RELAY_1_LABEL "O1"
    #define OPENKNX_SWA_CHANNEL_COUNT HW_RELAY_COUNT
    #define OPENKNX_SWA_SET_PINS HW_RELAY_1_GPIO
    #define OPENKNX_SWA_SET_ACTIVE_ON HIGH
    #define OPENKNX_SWA_MONOSTABLE // one pin per relay, active while the relay is on

    #define OPENKNX_BI_GPIO_COUNT 1
    #define OPENKNX_BI_GPIO_PINS 12 // SW
    #define OPENKNX_BI_ONLEVEL HIGH

    #define HW_TEMP_SENSOR
    #define OPENKNX_SWA_NTC_PIN 4
    // 10k series resistor, NTC 10k at 25 °C, B 3350 (assumed like the other Gen4 devices)
    #define OPENKNX_SWA_NTC_SERIES_RESISTOR 10000.0f
    #define OPENKNX_SWA_NTC_NOMINAL_RESISTANCE 10000.0f
    #define OPENKNX_SWA_NTC_NOMINAL_TEMP 25.0f
    #define OPENKNX_SWA_NTC_BETA 3350.0f

    #define SHELLY_BUTTON_GPIO 22
#endif

#ifdef DEVICE_SHELLY_1PM_MINI_GEN4
    // ============================================================================
    // Shelly 1PM Mini Gen4 - 1 relay, 1 switch input, power metering (BL0942 UART)
    // ============================================================================
    //   GPIO4  - NTC (ADC)             GPIO12 - Switch input     GPIO20 - BL0942 RX (from ESP TX)
    //   GPIO5  - LED (inverted)        GPIO19 - BL0942 TX (to ESP RX)  GPIO22 - Button (inverted, pull-up)
    //   GPIO10 - Relay
    // Source: GPIO map of automatous-io/shelly-1-gen4-matter-thread (docs/GPIO.md, hardware revision v0.1.1: BL0942 "TX
    // GPIO20, RX GPIO19, UART1", from the ESP's view like its 1PM Gen4 row). The only source found, not on the ESPHome
    // device pages. UART, button GPIO22 and LED GPIO5 (active low) match the firmware of the EM Mini Gen4 (same module).
    // NTC values assumed like the other Gen4 devices (10k/10k/B 3350). Not checked on a device.
    // Shelly keeps the partition table at 0x10000 (OpenKNX-Firmware-Loader group gen4a).
    // ============================================================================
    #define DEVICE_HW_ID 0x2525
    #define HW_INFO_LOGO "HardwareConfig/Others/Shelly/logo.png" // device card picture (<InfoImage>), found like an #include
    #define DEVICE_THIRD_PARTY
    #define DEVICE_ID "SHELLY-1PM-MINI-GEN4"
    #define DEVICE_NAME "Shelly 1PM Mini Gen4"
    #define DEVICE_FLASH_SIZE_MB 8
    #define HW_INFO_TEXT "Shelly 1PM Mini Gen4: 1 Relais, 1 Schalteingang, Leistungsmessung, Gerätetemperatur. KNX über WLAN."
    #define HW_INFO_URL "https://www.shelly.com"

    #define HW_RELAY_COUNT 1
    #define HW_RELAY_1_GPIO 10
    #define HW_RELAY_1_LABEL "O1"
    #define OPENKNX_SWA_CHANNEL_COUNT HW_RELAY_COUNT
    #define OPENKNX_SWA_SET_PINS HW_RELAY_1_GPIO
    #define OPENKNX_SWA_SET_ACTIVE_ON HIGH
    #define OPENKNX_SWA_MONOSTABLE // one pin per relay, active while the relay is on

    #define OPENKNX_BI_GPIO_COUNT 1
    #define OPENKNX_BI_GPIO_PINS 12 // SW
    #define OPENKNX_BI_ONLEVEL HIGH

    #define HW_POWER_METER
    #define OPENKNX_PWR_CHANNEL_COUNT 1 // measuring channels (OFM-PowerSensor), measuring channel n belongs to relay n
    #define OPENKNX_SWA_OVERLOAD_CURRENT 8000 // mA, highest current of the relay (datasheet 8 A), overload protection of the switch actuator
    #define HW_POWER_FREQUENCY // BL0942: line frequency
    #define OPENKNX_PWR_BL0942_UART_RX_PIN 19 // ESP RX
    #define OPENKNX_PWR_BL0942_UART_TX_PIN 20 // ESP TX
    #define OPENKNX_PWR_BL0942_UART Serial1 // 9600 baud, address 0, calibration with the ESPHome defaults

    #define HW_TEMP_SENSOR
    #define OPENKNX_SWA_NTC_PIN 4
    // 10k series resistor, NTC 10k at 25 °C, B 3350 (assumed like the other Gen4 devices)
    #define OPENKNX_SWA_NTC_SERIES_RESISTOR 10000.0f
    #define OPENKNX_SWA_NTC_NOMINAL_RESISTANCE 10000.0f
    #define OPENKNX_SWA_NTC_NOMINAL_TEMP 25.0f
    #define OPENKNX_SWA_NTC_BETA 3350.0f

    #define SHELLY_BUTTON_GPIO 22
#endif

#ifdef DEVICE_SHELLY_EM_MINI_GEN4
    // ============================================================================
    // Shelly EM Mini Gen4 - energy meter without relay (BL0942 UART, direct measurement, no current clamp), 1 button
    // ============================================================================
    //   GPIO5  - LED (inverted)        GPIO18 - BL0942 IRQ / zero crossing (not used)
    //   GPIO19 - BL0942 TX (to ESP RX) GPIO20 - BL0942 RX (from ESP TX)
    //   GPIO22 - Button (inverted, pull-up)
    // Source: Shelly firmware MiniEMG4 2.2.0, board init (UART1 9600 baud on GPIO19/20, IRQ GPIO18, system button GPIO22,
    // system LED GPIO5 active low; one BL0942 channel). The current clamp settings of that firmware are shared EM code and
    // not used on this device. No NTC. Not measured on a device; the BL0942 calibration of the module (ESPHome values of
    // the Mini Gen3) may not fit this shunt.
    // Shelly keeps the partition table at 0x10000 (OpenKNX-Firmware-Loader group gen4b, energy data partition emdata).
    // ============================================================================
    #define DEVICE_HW_ID 0x2523
    #define HW_INFO_LOGO "HardwareConfig/Others/Shelly/logo.png" // device card picture (<InfoImage>), found like an #include
    #define DEVICE_THIRD_PARTY
    #define DEVICE_ID "SHELLY-EM-MINI-GEN4"
    #define DEVICE_NAME "Shelly EM Mini Gen4"
    #define DEVICE_FLASH_SIZE_MB 8
    #define HW_INFO_TEXT "Shelly EM Mini Gen4: Energiemessung ohne Relais, Taste. KNX über WLAN."
    #define HW_INFO_URL "https://www.shelly.com"

    #define HW_RELAY_COUNT 0
    #define OPENKNX_SWA_CHANNEL_COUNT HW_RELAY_COUNT

    #define HW_POWER_METER
    #define OPENKNX_PWR_CHANNEL_COUNT 1 // one measuring channel without relay
    #define HW_POWER_FREQUENCY // BL0942: line frequency
    #define OPENKNX_PWR_BL0942_UART_RX_PIN 19 // ESP RX
    #define OPENKNX_PWR_BL0942_UART_TX_PIN 20 // ESP TX
    #define OPENKNX_PWR_BL0942_UART Serial1 // 9600 baud, address 0, calibration with the ESPHome defaults
    #define SHELLY_BL0942_IRQ_GPIO 18

    #define SHELLY_BUTTON_GPIO 22
#endif

#ifdef DEVICE_SHELLY_I4_GEN4
    // ============================================================================
    // Shelly i4 Gen4 - 4 switch inputs, no relay (ESP32-C6)
    // ============================================================================
    //   GPIO4  - Button (inverted, pull-up)   GPIO6  - Switch input SW3     GPIO10 - Switch input SW1
    //   GPIO5  - Switch input SW4             GPIO7  - Switch input SW2     GPIO11 - LED (inverted)
    // Source: board init of the Shelly firmware I4G4 2.2.0 (inputs in this order, button and LED like on the other Gen4
    // devices). The firmware sets up no NTC. Not measured on a device. Partition table like the 1 Gen4
    // (OpenKNX-Firmware-Loader group gen4a).
    // ============================================================================
    #define DEVICE_HW_ID 0x2526
    #define HW_INFO_LOGO "HardwareConfig/Others/Shelly/logo.png" // device card picture (<InfoImage>), found like an #include
    #define DEVICE_THIRD_PARTY
    #define DEVICE_ID "SHELLY-I4-GEN4"
    #define DEVICE_NAME "Shelly i4 Gen4"
    #define DEVICE_FLASH_SIZE_MB 8
    #define HW_INFO_TEXT "Shelly i4 Gen4: 4 Schalteingänge, kein Relais. KNX über WLAN."
    #define HW_INFO_URL "https://www.shelly.com"

    #define HW_RELAY_COUNT 0
    #define OPENKNX_SWA_CHANNEL_COUNT HW_RELAY_COUNT

    #define OPENKNX_BI_GPIO_COUNT 4
    #define OPENKNX_BI_GPIO_PINS 10, 7, 6, 5 // SW1, SW2, SW3, SW4
    #define OPENKNX_BI_ONLEVEL HIGH

    #define SHELLY_BUTTON_GPIO 4
#endif

#pragma endregion

#pragma region "Shelly common (all devices above)"

#if defined(DEVICE_HW_ID) && (DEVICE_HW_ID >= 0x2500) && (DEVICE_HW_ID <= 0x25FF)
    // every Shelly here has a Bluetooth LE radio (ESP32 / ESP32-C3 / ESP32-C6); whether a firmware uses it is a build decision
    #define HW_BLE

    // no KNX TP transceiver on a Shelly: KNX over IP, WiFi unless the env chooses otherwise
    #if !defined(KNX_IP_LAN) && !defined(KNX_IP_WIFI)
        #define KNX_IP_WIFI
    #endif

    // prog button = the device button (Plus 1/1PM: GPIO25, the other devices set SHELLY_BUTTON_GPIO; Plug S Gen3: none, its
    // button is the switch input)
    #ifndef SHELLY_BUTTON_GPIO
        #if defined(DEVICE_SHELLY_PLUS_1) || defined(DEVICE_SHELLY_PLUS_1PM)
            #define SHELLY_BUTTON_GPIO 25
        #endif
    #endif
    #if !defined(PROG_BUTTON_PIN) && defined(SHELLY_BUTTON_GPIO)
        #define PROG_BUTTON_PIN SHELLY_BUTTON_GPIO
        #define PROG_BUTTON_PIN_INTERRUPT_ON FALLING // inverted, pull-up
    #endif

    // prog LED = the status LED (Plus: GPIO0, 2PM Gen3: GPIO2, 1PM Mini Gen3, PM Mini Gen3, 1PM Gen3, 1 Mini Gen3 and the Plus
    // Minis: GPIO0, 1 Gen3: GPIO19, Plug M Gen3: GPIO18 (red), i4 Gen3: GPIO9, i4 Gen4: GPIO11, all inverted); Plug S Gen3,
    // Outdoor Plug S Gen3, Plug PM Gen3 and Plus Plug S: first LED of the WS2812 ring (set above), Plus i4 and
    // Multicolor Bulb Gen3: no LED
    #ifndef PROG_LED_PIN
        #if defined(DEVICE_SHELLY_PLUS_1) || defined(DEVICE_SHELLY_PLUS_1PM) || defined(DEVICE_SHELLY_PLUS_2PM_V015) || defined(DEVICE_SHELLY_PLUS_2PM_V019)
            #define PROG_LED_PIN 0 // strapping pin, output only after boot
            #define PROG_LED_PIN_ACTIVE_ON LOW
        #elif defined(DEVICE_SHELLY_1PM_MINI_GEN3) || defined(DEVICE_SHELLY_PM_MINI_GEN3) || defined(DEVICE_SHELLY_1PM_GEN3) || defined(DEVICE_SHELLY_1_MINI_GEN3) || defined(DEVICE_SHELLY_PLUS_1_MINI) || defined(DEVICE_SHELLY_PLUS_1PM_MINI) || defined(DEVICE_SHELLY_PLUS_PM_MINI)
            #define PROG_LED_PIN 0 // no strapping pin on the C3
            #define PROG_LED_PIN_ACTIVE_ON LOW
        #elif defined(DEVICE_SHELLY_1_GEN3)
            #define PROG_LED_PIN 19
            #define PROG_LED_PIN_ACTIVE_ON LOW
        #elif defined(DEVICE_SHELLY_PLUG_M_GEN3)
            #define PROG_LED_PIN 18 // red part of the RGB LED (common anode)
            #define PROG_LED_PIN_ACTIVE_ON LOW
        #elif defined(DEVICE_SHELLY_I4_GEN4)
            #define PROG_LED_PIN 11
            #define PROG_LED_PIN_ACTIVE_ON LOW
        #elif defined(DEVICE_SHELLY_I4_GEN3)
            #define PROG_LED_PIN 9 // strapping pin of the C3 (boot mode), output only after boot
            #define PROG_LED_PIN_ACTIVE_ON LOW
        #elif defined(DEVICE_SHELLY_1_GEN4) || defined(DEVICE_SHELLY_1PM_GEN4) || defined(DEVICE_SHELLY_2PM_GEN4)
            #define PROG_LED_PIN 0 // no strapping pin on the C6
            #define PROG_LED_PIN_ACTIVE_ON LOW
        #elif defined(DEVICE_SHELLY_EM_MINI_GEN4) || defined(DEVICE_SHELLY_1_MINI_GEN4) || defined(DEVICE_SHELLY_1PM_MINI_GEN4)
            #define PROG_LED_PIN 5
            #define PROG_LED_PIN_ACTIVE_ON LOW
        #elif defined(DEVICE_SHELLY_2PM_GEN3)
            #define PROG_LED_PIN 2 // strapping pin
            #define PROG_LED_PIN_ACTIVE_ON LOW
        #else
            #define PROG_LED_PIN (-1) // no LED (i4: not documented)
            #define PROG_LED_PIN_ACTIVE_ON HIGH
        #endif
    #endif

    #ifndef SERIAL_DEBUG
        #define SERIAL_DEBUG Serial
    #endif
#endif

#pragma endregion

/*
 * ============================================================================
 * Examples
 * ============================================================================
 *
 * 1) Register the header (include/HardwareConfig.h, next to the other vendors):
 *        #include "HardwareConfig/Others/Shelly/Devices.h"
 *
 * 2) PlatformIO env per device (platformio.custom.ini of the OAM):
 *        [env:release_SHELLY_PLUS_2PM]
 *        extends = <ESP32 release base env of the OAM>   ; Gen3 = ESP32-C3, 8 MB
 *        build_flags = ${RELEASE.build_flags} -D DEVICE_SHELLY_PLUS_2PM_V019
 *
 * 3) Firmware: the module defines (OPENKNX_SWA_*, OPENKNX_BI_*, OPENKNX_SLED_*) come from this header, the OAM only
 *    includes HardwareConfig.h (include/hardware.h) and adds what is application code, e.g. LED_INIT().
 *
 * 4) ETS: the manifest (HardwareManifest.xml) turns the same defines into feature flags (BinaryInputs and StatusLeds
 *    come from Common.caps.xml):
 *        <Value name="Relays" text="Schaltkanäle" expr="HW_RELAY_COUNT" default="0" max="16" />
 *        <Capability name="PowerMeter"  text="Leistungsmessung" expr="defined(HW_POWER_METER)" />
 *        <Capability name="Temperature" text="Gerätetemperatur" expr="defined(HW_TEMP_SENSOR)" />
 *    and in the module XML:
 *        <choose ParamRefId="%HWP_SelectRef%">          <!-- one choose per feature -->
 *          <when test="%HWP_VAL_Relays_GE_1%"> ... switch actuator channels ... </when>
 *        </choose>
 *        <choose ParamRefId="%HWP_SelectRef%">
 *          <when test="%HWP_VAL_Relays_GE_2%"> ... cover (SHC) ... </when>
 *        </choose>
 *        <choose ParamRefId="%HWP_SelectRef%">
 *          <when test="%HWP_VAL_BinaryInputs_GE_1%"> ... binary inputs ... </when>
 *        </choose>
 *        <choose ParamRefId="%HWP_SelectRef%">
 *          <when test="%HWP_CAP_PowerMeter%"> ... power / energy KOs ... </when>
 *        </choose>
 *    Boards in the manifest: <Board define="DEVICE_SHELLY_PLUS_1" /> ... or <Boards platformio="release_*" />
 */
