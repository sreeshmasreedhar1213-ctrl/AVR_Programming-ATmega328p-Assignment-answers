/*
 * Oneway traffic light controller.c
 *
 * Created: 13-06-2026 12:57:13
 * Author : ashwi
 */ 

#include <avr/io.h>

// Simple delay function using loops
void delay_seconds(unsigned int seconds)
{
	unsigned long i, j;

	for (i = 0; i < seconds; i++)
	{
		for (j = 0; j < 50000; j++)
		{
			// Do nothing, just waste time
		}
	}
}

int main(void)
{
	// Set PB0, PB1, and PB2 as outputs
	DDRB |= (1 << PB0) | (1 << PB1) | (1 << PB2);

	while (1)
	{
		// Green ON for 10 seconds
		PORTB = (1 << PB0);
		delay_seconds(10);

		// Orange ON for 3 seconds
		PORTB = (1 << PB1);
		delay_seconds(3);

		// Red ON for 10 seconds
		PORTB = (1 << PB2);
		delay_seconds(10);
	}

	return 0;
}
