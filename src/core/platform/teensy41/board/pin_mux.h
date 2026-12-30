#ifndef TEENSY41_PIN_MUX_H
#define TEENSY41_PIN_MUX_H

#if defined(__cplusplus)
extern "C" {
#endif

void BOARD_InitBootPins(void);

/* Audio shield 1 (plugged on): SAI1. MCLK 23, BCLK 21, LRCLK 20, TX data 7, RX data 8. */
void BOARD_InitSai1Pins(void);
/* Audio shield 2 (wired): SAI2. MCLK 33, BCLK 4, LRCLK 3, TX data 2, RX data 5. */
void BOARD_InitSai2Pins(void);
/* SGTL5000 control: LPI2C1. SCL 19, SDA 18. */
void BOARD_InitCodecI2cPins(void);
/* USB host port (the 5 pads by the Ethernet pads): 5 V switch enable. D+/D- are dedicated pins. */
void BOARD_InitUsbHostPins(void);
/* SPI display: LPSPI4. SCK 13 (so no more LED), MOSI 11, MISO 12; as GPIO: CS 10, D/C 9, RST 2. */
void BOARD_InitDisplayPins(void);
/* Bare 4-wire resistive touch panel: Y+ 16 (A2), X- 17 (A3), X+ 4, Y- 5. All GPIO; A2 and A3
   are also ADC inputs. */
void BOARD_InitTouchPins(void);
/* Digital inputs with pull-ups, two rotary encoders with press switches: pins 26
   to 31. The radio's configuration says which is which. See teensy41/gpio. */
void BOARD_InitDigitalInputPins(void);

#if defined(__cplusplus)
}
#endif

#endif /* TEENSY41_PIN_MUX_H */
