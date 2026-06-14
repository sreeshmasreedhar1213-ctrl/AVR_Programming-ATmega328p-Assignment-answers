/*
 * Controlling LED Brightness.c
 *
 * Created: 13-06-2026 13:29:07
 * Author : ashwi
 */ 
#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>

int level = 0;

// Function to update PWM duty cycle
void updatePWM(int level)
{
	switch(level)
	{
		case 0:
		OCR0A = 64;    // 25%
		break;

		case 1:
		OCR0A = 128;   // 50%
		break;

		case 2:
		OCR0A = 192;   // 75%
		break;

		case 3:
		OCR0A = 255;   // 100%
		break;
	}
}

int main(void)
{
	// PD6 (OC0A) as output
	DDRD |= (1 << PD6);

	// PD2 as input
	DDRD &= ~(1 << PD2);

	// Enable pull-up resistor
	PORTD |= (1 << PD2);

	// Timer0 Fast PWM Mode
	TCCR0A |= (1 << WGM00) | (1 << WGM01);

	// Non-inverting PWM on OC0A
	TCCR0A |= (1 << COM0A1);

	// Prescaler = 64
	TCCR0B |= (1 << CS01) | (1 << CS00);

	// Start at 25%
	updatePWM(level);

	while (1)
	{
		// Button pressed?
		if (!(PIND & (1 << PD2)))
		{
			level++;

			if (level > 3)
			level = 0;

			updatePWM(level);

			// Wait for button release
			while (!(PIND & (1 << PD2)));

			// Debounce delay
			_delay_ms(50);
		}
	}

	return 0;
}

