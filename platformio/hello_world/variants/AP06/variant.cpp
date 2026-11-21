#include <Arduino.h>
#include "pinmux.inc"

static const uint16_t gpioOnly[] = {LAST_ITEM_GUARD};
static const uint16_t analogDac[] = {PIN_DAC | CHANNEL_0, PIN_ANALOG | CHANNEL_9 | LAST_ITEM_GUARD};

extern "C" const PinMuxCfg_t g_pin_cfg[] = {
    {BSP_IO_PORT_01_PIN_10, P110},      // D0  / F18 / RXD9
    {BSP_IO_PORT_01_PIN_09, P109},      // D1  / F20 / TXD9
    {BSP_IO_PORT_00_PIN_00, P000},      // D2
    {BSP_IO_PORT_00_PIN_15, P015},      // D3
    {BSP_IO_PORT_00_PIN_13, P013},      // D4
    {BSP_IO_PORT_01_PIN_11, P111},      // D5
    {BSP_IO_PORT_09_PIN_15, gpioOnly},  // D6
    {BSP_IO_PORT_00_PIN_12, P012},      // D7
    {BSP_IO_PORT_01_PIN_02, P102},      // D8
    {BSP_IO_PORT_03_PIN_01, P301},      // D9
    {BSP_IO_PORT_09_PIN_14, gpioOnly},  // D10 / CS
    {BSP_IO_PORT_02_PIN_13, P213},      // D11 / MOSI1
    {BSP_IO_PORT_02_PIN_12, P212},      // D12 / MISO1
    {BSP_IO_PORT_01_PIN_12, P112},      // D13 / SCK1
    {BSP_IO_PORT_00_PIN_14, analogDac}, // A0
    {BSP_IO_PORT_01_PIN_01, P101},      // A1
    {BSP_IO_PORT_01_PIN_00, P100},      // A2
    {BSP_IO_PORT_00_PIN_01, P001},      // A3
    {BSP_IO_PORT_00_PIN_11, P011},      // A4
    {BSP_IO_PORT_00_PIN_10, P010},      // A5
    {BSP_IO_PORT_04_PIN_07, P407},      // SDA / F23
    {BSP_IO_PORT_04_PIN_08, P408},      // SCL / F25
};
static_assert(sizeof(g_pin_cfg) / sizeof(g_pin_cfg[0]) == PINS_COUNT);

int32_t getPinIndex(bsp_io_port_pin_t pin) {
    for (int32_t index = 0; index < PINS_COUNT; ++index) {
        if (g_pin_cfg[index].pin == pin) {
            return index;
        }
    }
    return -1;
}

// Arduino configures the pins when a sketch opens a peripheral.
extern "C" const ioport_cfg_t g_bsp_pin_cfg = {};

void initVariant() {
    // AP06 has no 32.768 kHz crystal. The Arduino timebase uses AGT on PCLKB.
    R_BSP_RegisterProtectDisable(BSP_REG_PROTECT_CGC);
    R_SYSTEM->SOSCCR_b.SOSTP = 1;
    R_BSP_RegisterProtectEnable(BSP_REG_PROTECT_CGC);
    R_IOPORT_Open(&g_ioport_ctrl, &g_bsp_pin_cfg);
}
