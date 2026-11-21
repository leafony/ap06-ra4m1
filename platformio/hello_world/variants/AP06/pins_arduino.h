#pragma once

#include <stdint.h>

#define PINS_COUNT 22
#define NUM_DIGITAL_PINS PINS_COUNT
#define NUM_ANALOG_INPUTS 6
#define NUM_ANALOG_OUTPUTS 1

enum {
    D0, D1, D2, D3, D4, D5, D6, D7, D8, D9, D10, D11, D12, D13,
    A0, A1, A2, A3, A4, A5, SDA, SCL
};

#define PIN_A0 A0
#define PIN_A1 A1
#define PIN_A2 A2
#define PIN_A3 A3
#define PIN_A4 A4
#define PIN_A5 A5
#define DAC8_HOWMANY 0
#define DAC12_HOWMANY 1
#define DAC A0
#define IS_DAC(p) ((p) == DAC)
#define DAC_ADDRESS_12_CH0 R_DAC_BASE
#define AR_INTERNAL_VOLTAGE 1.43f
#define digitalPinHasPWM(p) (IS_PIN_PWM(getPinCfgs(p, PIN_CFG_REQ_PWM)[0]))

#define SERIAL_HOWMANY 1
#define UART1_RX_PIN D0
#define UART1_TX_PIN D1

#define WIRE_HOWMANY 1
#define WIRE_INTERFACES_COUNT WIRE_HOWMANY
#define WIRE_SDA_PIN SDA
#define WIRE_SCL_PIN SCL

#define SPI_HOWMANY 1
#define PIN_SPI_CS D10
#define PIN_SPI_MOSI D11
#define PIN_SPI_MISO D12
#define PIN_SPI_SCK D13
#define FORCE_SPI_MODE MODE_SCI
static const uint8_t SS = PIN_SPI_CS, CS = PIN_SPI_CS;
static const uint8_t MOSI = PIN_SPI_MOSI, MISO = PIN_SPI_MISO, SCK = PIN_SPI_SCK;

#define GTP32_HOWMANY 2
#define GTP16_HOWMANY 6
#define GPT_HOWMANY 8
#define AGT_HOWMANY 2
#define EXT_INTERRUPTS_HOWMANY 2
#define CAN_HOWMANY 0
#define RTC_HOWMANY 0

#ifdef __cplusplus
extern "C" {
#endif
void iic_slave_tei_isr(void);
void iic_slave_eri_isr(void);
#ifdef __cplusplus
}
#endif
