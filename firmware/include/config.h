#ifndef CONFIG_H
#define CONFIG_H

#include <avr/io.h>

#define OW_PORT     PORTB
#define OW_DDR      DDRB
#define OW_PIN      PINB
#define OW_BIT      PB0

#define HEATER_PORT     PORTB
#define HEATER_DDR      DDRB
#define HEATER_BIT      PB1

#define LCD_DDR         DDRD
#define LCD_PORT        PORTD
#define RS              PD0
#define E               PD1

#define BTN_DDR         DDRC
#define BTN_PORT        PORTC
#define BTN_PIN         PINC
#define BTN_START       PC0
#define BTN_DOWN        PC1
#define BTN_UP          PC2
#define BTN_PROFIL      PC3

#endif  // CONFIG_H