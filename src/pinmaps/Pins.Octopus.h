// -------------------------------------------------------------------------------------------------
// Pinmap for the BTT Octopus Version 1.1 (STM32F446)
// Motor/UART/I2C/EXP1/EXP2 pins verified against Marlin's pins_BTT_OCTOPUS_V1_common.h (STM32F4 variant).
#pragma once

#if defined(STM32F446xx)

// Serial: Built in USB (not TTL)
// USART3 (2x8 WIFI header): RX Pin PD9, TX Pin PD8; same header has ESP IO0 PD7, IO4 PD10, EN PG8, RST PG7, 3.3V, GND
// Serial3 (TFT header): RX3 Pin PD6, TX3 Pin PD5 (same header wiring as Octopus Pro, not independently re-verified for the non-Pro board)

#if SERIAL_A_BAUD_DEFAULT != OFF
  #define SERIAL_A              Serial
#endif

// The legacy TMC2209 driver defaults SERIAL_TMC_RX_DISABLE to true, passing rx=-1 (OFF) into
// SoftwareSerial's constructor. STM32duino's SoftwareSerial takes the RX pin as an unsigned
// pin_size_t, so -1 wraps to a garbage pin number, the constructor's GPIO clock lookup fails,
// and it calls the noreturn _Error_Handler() -> while(1) {} -- a silent permanent hang with no
// further boot output. Force a real RX pin instead (see AXISn_M3_PIN below, set equal to each
// axis's M2/tx pin for genuine single-wire half-duplex, since M3/MISO isn't actually wired to
// the TMC2209's UART line on this board -- it's only real for SPI-mode drivers). (Same override
// used by Pins.SKR_PRO.h for a related reason.)
#ifndef SERIAL_TMC_RX_DISABLE
  #define SERIAL_TMC_RX_DISABLE false
#endif
#if SERIAL_B_BAUD_DEFAULT != OFF
  #define SERIAL_B              HardSerial
  #define SERIAL_B_RX           PD9
  #define SERIAL_B_TX           PD8
#endif
#if SERIAL_C_BAUD_DEFAULT != OFF
  #define SERIAL_C              HardSerial
  #define SERIAL_C_RX           PD6
  #define SERIAL_C_TX           PD5
#endif

// Connector Labeled I2C uses PB8 (SCL) and PB9 (SDA)
#define I2C_SCL_PIN             PB8
#define I2C_SDA_PIN             PB9

// Use software serial for GPS

// The multi-purpose pins (automatically associated with Auxiliary Features)
#define AUX1_PIN                PA2              // Connector Labeled HE0
#define AUX2_PIN                PA3              // Connector Labeled HE1
#define AUX3_PIN                PB10             // Connector Labeled HE2
#define AUX4_PIN                PB11             // Connector Labeled HE3
#define AUX5_PIN                PA1              // Connector Labeled BED-OUT
#define AUX6_PIN                PA8              // Connector Labeled FAN0
#define AUX7_PIN                PE5              // Connector Labeled FAN1
#define AUX8_PIN                PD12             // Connector Labeled FAN2

// Thermistor (temperature) sensor inputs have built-in 4.7K Ohm pullups and a 10uF cap for noise supression
#ifndef FEATURE1_TEMPERATURE_PIN
  #define FEATURE1_TEMPERATURE_PIN PF4           // Connector Labeled T0/TH0
#endif
#ifndef FEATURE2_TEMPERATURE_PIN
  #define FEATURE2_TEMPERATURE_PIN PF5           // Connector Labeled T1
#endif
#ifndef FEATURE3_TEMPERATURE_PIN
  #define FEATURE3_TEMPERATURE_PIN PF6           // Connector Labeled T2
#endif
#ifndef FEATURE4_TEMPERATURE_PIN
  #define FEATURE4_TEMPERATURE_PIN PF7           // Connector Labeled T3
#endif
#ifndef FEATURE5_TEMPERATURE_PIN
  #define FEATURE5_TEMPERATURE_PIN PF3           // Connector Labeled TB
#endif
#ifndef FOCUSER_TEMPERATURE_PIN
  #define FOCUSER_TEMPERATURE_PIN  PF7           // Connector Labeled T3
#endif

// The PEC index sense is a logic level input, resets the PEC index on rising edge then waits for 60 seconds before allowing another reset
#ifndef PEC_SENSE_PIN
  #define PEC_SENSE_PIN         PB7              // Connector labeled Z-PROBE (Analog or Digital)
#endif

// The status LED is a two wire jumper with a 10k resistor in series to limit the current to the LED
#ifndef STATUS_LED_PIN
  #define STATUS_LED_PIN        PD13             // Connector Labeled FAN3
#endif
#ifndef MOUNT_LED_PIN
  #define MOUNT_LED_PIN         PD14             // Connector Labeled FAN4
#endif
#ifndef RETICLE_LED_PIN
  #define RETICLE_LED_PIN       PD15             // Connector Labeled FAN5
#endif

#ifdef STATUS_LED_ON_STATE
#undef STATUS_LED_ON_STATE
#endif
#define STATUS_LED_ON_STATE     HIGH
#ifdef MOUNT_LED_ON_STATE
#undef MOUNT_LED_ON_STATE
#endif
#define MOUNT_LED_ON_STATE      HIGH

// For a piezo buzzer
#ifndef STATUS_BUZZER_PIN
  #define STATUS_BUZZER_PIN     PE11             // Connector Labeled PS-ON
#endif

// The PPS pin is a 3.3V logic input, OnStep measures time between rising edges and adjusts the internal sidereal clock frequency
#ifndef PPS_SENSE_PIN
  #define PPS_SENSE_PIN         PC0              // Connector Labeled PWRDET
#endif

// The limit switch sense is a logic level input normally pull high (2k resistor,) shorted to ground it stops gotos/tracking
#ifndef LIMIT_SENSE_PIN
  #define LIMIT_SENSE_PIN       PG6              // Endstop Connector Labeled X-STOP
#endif

// Axis1 RA/Azm step/dir driver (Labeled Motor0/X)
#define AXIS1_ENABLE_PIN        PF14
#define AXIS1_M0_PIN            PA7              // SPI MOSI
#define AXIS1_M1_PIN            PA5              // SPI SCK
#define AXIS1_M2_PIN            PC4              // SPI CS / single-wire UART (tx)
#define AXIS1_M3_PIN            PC4              // = M2 for TMC2209 half-duplex single-wire UART (rx)
#define AXIS1_STEP_PIN          PF13
#define AXIS1_DIR_PIN           PF12
#ifndef AXIS1_SENSE_HOME_PIN
  #define AXIS1_SENSE_HOME_PIN  PG6              // Endstop Connector Labeled X-STOP
#endif

// Axis2 Dec/Alt step/dir driver (Labeled Motor1/Y)
#define AXIS2_ENABLE_PIN        PF15
#define AXIS2_M0_PIN            PA7              // SPI MOSI
#define AXIS2_M1_PIN            PA5              // SPI SCK
#define AXIS2_M2_PIN            PD11             // SPI CS / single-wire UART (tx)
#define AXIS2_M3_PIN            PD11             // = M2 for TMC2209 half-duplex single-wire UART (rx)
#define AXIS2_STEP_PIN          PG0
#define AXIS2_DIR_PIN           PG1
#ifndef AXIS2_SENSE_HOME_PIN
  #define AXIS2_SENSE_HOME_PIN  PG9              // Endstop Connector Labeled Y-STOP
#endif

// For rotator stepper driver (Labeled Motor2/Z)
#define AXIS3_ENABLE_PIN        PG5
#define AXIS3_M0_PIN            PA7              // SPI MOSI
#define AXIS3_M1_PIN            PA5              // SPI SCK
#define AXIS3_M2_PIN            PC6              // SPI CS / single-wire UART (tx)
#define AXIS3_M3_PIN            PC6              // = M2 for TMC2209 half-duplex single-wire UART (rx)
#define AXIS3_STEP_PIN          PF11
#define AXIS3_DIR_PIN           PG3

// For focuser1 stepper driver (Labeled Motor3/Z2)
#define AXIS4_ENABLE_PIN        PA0
#define AXIS4_M0_PIN            PA7              // SPI MOSI
#define AXIS4_M1_PIN            PA5              // SPI SCK
#define AXIS4_M2_PIN            PC7              // SPI CS / single-wire UART (tx)
#define AXIS4_M3_PIN            PC7              // = M2 for TMC2209 half-duplex single-wire UART (rx)
#define AXIS4_STEP_PIN          PG4
#define AXIS4_DIR_PIN           PC1

// For focuser2 stepper driver (Labeled Motor4/E0)
#define AXIS5_ENABLE_PIN        PG2
#define AXIS5_M0_PIN            PA7              // SPI MOSI
#define AXIS5_M1_PIN            PA5              // SPI SCK
#define AXIS5_M2_PIN            PF2              // SPI CS / single-wire UART (tx)
#define AXIS5_M3_PIN            PF2              // = M2 for TMC2209 half-duplex single-wire UART (rx)
#define AXIS5_STEP_PIN          PF9
#define AXIS5_DIR_PIN           PF10

// For focuser3 stepper driver (Labeled Motor5/E1)
#define AXIS6_ENABLE_PIN        PF1
#define AXIS6_M0_PIN            PA7              // SPI MOSI
#define AXIS6_M1_PIN            PA5              // SPI SCK
#define AXIS6_M2_PIN            PE4              // SPI CS / single-wire UART (tx)
#define AXIS6_M3_PIN            PE4              // = M2 for TMC2209 half-duplex single-wire UART (rx)
#define AXIS6_STEP_PIN          PC13
#define AXIS6_DIR_PIN           PF0

// Additional driver slots present on the board (Labeled Motor6/E2 and Motor7/E3) are not
// mapped to an OnStepX axis by default since OnStepX supports at most 9 axes (Axis1-9) and
// this pinmap already accounts for 6. Define AXIS7_*/AXIS8_* here using PE2/PE3/PD4/PE1
// (Motor6) and PE6/PA14/PE0/PD3 (Motor7) if a 7th/8th axis is ever needed.

// ST4 interface (Connector Labeled EXP1 which has Gnd and +5V so near ideal)
#define ST4_RA_W_PIN            PE14             // ST4 RA- West
#define ST4_DEC_S_PIN           PE15             // ST4 DE- South
#define ST4_DEC_N_PIN           PE12             // ST4 DE+ North
#define ST4_RA_E_PIN            PE13             // ST4 RA+ East

#else
#error "Wrong processor for this configuration!"

#endif
