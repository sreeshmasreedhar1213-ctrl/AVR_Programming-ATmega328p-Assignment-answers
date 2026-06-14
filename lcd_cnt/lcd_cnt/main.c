/*
 * lcd_cnt.c
 *
 * Created: 13-06-2026 13:47:54
 * Author : ashwi
 */ 

#include <avr/io.h>
#include <util/delay.h>

unsigned long counter = 0;

// ---------------- LCD BASIC FUNCTIONS (simplified) ----------------
void lcd_command(unsigned char cmd) { }
void lcd_data(unsigned char data) { }
void lcd_init() { }
void lcd_print(char *str) { }

// Print 9-digit number
void lcd_print_number(unsigned long num)
{
	char buf[10];
	int i;

	for (i = 8; i >= 0; i--)
	{
		buf[i] = (num % 10) + '0';
		num /= 10;
	}
	buf[9] = '\0';

	lcd_print(buf);
}

// ---------------- BUTTON PRESS TIME CHECK ----------------
int get_press_time()
{
	int time = 0;

	while (!(PIND & (1 << PD2)))
	{
		_delay_ms(100);
		time++;
	}

	return time; // in 100ms units
}

// ---------------- MAIN ----------------
int main(void)
{
	DDRD &= ~(1 << PD2);   // button input
	PORTD |= (1 << PD2);   // pull-up

	lcd_init();

	lcd_print_number(counter);

	while (1)
	{
		if (!(PIND & (1 << PD2)))
		{
			int press_time = get_press_time();

			if (press_time >= 20)   // 2 seconds = 20 × 100ms
			{
				counter = 0;        // long press reset
			}
			else
			{
				counter++;          // short press increment
			}

			lcd_print_number(counter);

			_delay_ms(300); // debounce
		}
	}
}
