/*
 * Toggle LED_Momentary pushbutton.c
 *
 * Created: 13-06-2026 12:37:57
 * Author : ashwi
 */ 
#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>

int main(void)
{
	// Set PD0 and PD1 as outputs (LEDs)
	DDRD |= (1 << PD0) | (1 << PD1);

	// Set PD2 as input (Button)
	DDRD &= ~(1 << PD2);

	// Enable internal pull-up resistor on PD2
	PORTD |= (1 << PD2);

	// Start with Red LED ON and Green LED OFF
	PORTD |= (1 << PD0);
	PORTD &= ~(1 << PD1);

	while (1)
	{
		// Check if button is pressed
		if (!(PIND & (1 << PD2)))
		{
			// Toggle both LEDs
			PORTD ^= (1 << PD0);
			PORTD ^= (1 << PD1);

			// Wait until button is released
			while (!(PIND & (1 << PD2)));

			// Small delay for debouncing
			_delay_ms(50);
		}
	}

	return 0;
}
