/*
 * Managing traffic light sequence.c
 *
 * Created: 13-06-2026 13:00:15
 * Author : ashwi
 */ 
#define F_CPU 16000000UL
#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>

volatile unsigned char emergencyFlag = 0;

// Interrupt Service Routine for INT0
ISR(INT0_vect)
{
	emergencyFlag = 1;   // Set flag only
}

int main(void)
{
	// Set LEDs as outputs
	DDRB |= (1 << PB0) | (1 << PB1) | (1 << PB2);

	// Configure INT0 (PD2) as input
	DDRD &= ~(1 << PD2);

	// Enable pull-up resistor on PD2
	PORTD |= (1 << PD2);

	// INT0 on falling edge
	EICRA |= (1 << ISC01);
	EICRA &= ~(1 << ISC00);

	// Enable INT0
	 EIMSK |= (1 << INT0);

	// Enable global interrupts
	sei();

	while (1)
	{
		// GREEN light
		PORTB = (1 << PB0);
		_delay_ms(10000);

		if (emergencyFlag)
		{
			PORTB = (1 << PB0);   // Priority Green
			_delay_ms(5000);
			emergencyFlag = 0;
		}

		// ORANGE light
		PORTB = (1 << PB1);
		_delay_ms(3000);

		if (emergencyFlag)
		{
			PORTB = (1 << PB0);
			_delay_ms(5000);
			emergencyFlag = 0;
		}

		// RED light
		PORTB = (1 << PB2);
		_delay_ms(10000);

		if (emergencyFlag)
		{
			PORTB = (1 << PB0);
			_delay_ms(5000);
			emergencyFlag = 0;
		}
	}

	return 0;
}

