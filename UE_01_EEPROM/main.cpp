#include "lcd.h"
#include "lcd_definitions.h"
#include <lcd.c>
#include <stdio.h>
#include <stdlib.h>
#include <avr/io.h>
#include <avr/interrupt.h>
#include <avr/eeprom.h>
#include <util/delay.h>

uint8_t seed;
uint8_t num;

void DisplayLCD(char* buffer)
{
    lcd_clrscr();
    lcd_puts(buffer);
}

int main()
{
    _delay_ms(1000);
    cli();
    DDRB &= ~((1 << PB2) | (1 << PB3));
    PORTB |= ((1 << PB2) | (1 << PB3));

    TCCR0A = 0x00;
    TCCR0B = (1 << CS02);

    EIMSK |= (1 << INT0) | (1 << INT1);
    EICRA |= (1 << ISC01) | (1 << ISC11);

    lcd_init(LCD_DISP_ON_CURSOR);
    lcd_clrscr();

    sei();

    while (1)
    {

    }

}

ISR(INT0_vect)
{
    lcd_clrscr();
    seed = TCNT0;
    srand(seed);
    num = rand();
    eeprom_write_byte((uint8_t*)46, num);
    DisplayLCD("Zahl gespeichert");
}

ISR(INT1_vect)
{
    lcd_clrscr();
    num = eeprom_read_byte((uint8_t*)46);
    char buffer[16];
    sprintf(buffer, "%d", num);
    DisplayLCD(buffer);
}