/*
 * Duty_pwm.c
 *
 * Created: 13-06-2026 13:36:30
 * Author : ashwi
 */ 
#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>

unsigned char level = 0;

// Function to set duty cycle
void setDutyCycle(unsigned char level)
{
	switch(level)
	{
		case 0: OCR0A = 64;   break;   // 25%
		case 1: OCR0A = 128;  break;   // 50%
		case 2: OCR0A = 192;  break;   // 75%
		case 3: OCR0A = 0;    break;   // 100% OFF
	}
}

int main(void)
{
	// OC0A (PD6) as output
	DDRD |= (1 << PD6);

	// Button (PD2) as input
	DDRD &= ~(1 << PD2);

	// Enable pull-up resistor on PD2
	PORTD |= (1 << PD2);

	// Timer0 Fast PWM mode
	TCCR0A |= (1 << WGM00) | (1 << WGM01);

	// Non-inverting mode
	TCCR0A |= (1 << COM0A1);

	// Prescaler = 64
	TCCR0B |= (1 << CS01) | (1 << CS00);

	// Start at 25% duty cycle
	setDutyCycle(level);

	while (1)
	{
		// Button pressed (active LOW)
		if (!(PIND & (1 << PD2)))
		{
			_delay_ms(50); // debounce delay

			// Confirm still pressed
			if (!(PIND & (1 << PD2)))
			{
				level++;

				if (level > 3)
				level = 0;

				setDutyCycle(level);

				// Wait until button is released
				while (!(PIND & (1 << PD2)));
			}
		}
	}
}
