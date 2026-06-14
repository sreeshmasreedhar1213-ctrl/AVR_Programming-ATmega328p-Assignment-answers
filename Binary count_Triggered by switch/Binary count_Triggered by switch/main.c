/*
 * Binary count_Triggered by switch.c
 *
 * Created: 13-06-2026 12:50:56
 * Author : ashwi
 */ 
#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>

unsigned char count = 0;

// Function to display the count on LEDs
void displayCount(unsigned char value)
{
	PORTB = value & 0x0F;   // Show only the lower 4 bits
}

int main(void)
{
	// Set PB0-PB3 as outputs
	DDRB = 0x0F;

	// Set PD2 as input
	DDRD &= ~(1 << PD2);

	// Enable pull-up resistor on PD2
	PORTD |= (1 << PD2);

	// Display initial count (0000)
	displayCount(count);

	while (1)
	{
		// Check if button is pressed
		if (!(PIND & (1 << PD2)))
		{
			count++;

			// Reset to 0 after 15
			if (count > 15)
			{
				count = 0;
			}

			// Update LEDs
			displayCount(count);

			// Wait until button is released
			while (!(PIND & (1 << PD2)));

			// Debounce delay
			_delay_ms(50);
		}
	}

	return 0;
}

