/*
 * Train_Animation.c
 *
 * Created: 13-06-2026 12:45:33
 * Author : ashwi
 */ 
#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>

int main(void)
{
	int i;

	// Set all PORTB pins as outputs
	DDRB = 0xFF;

	while (1)
	{
		// Move the LED from PB0 to PB7
		for (i = 0; i < 8; i++)
		{
			PORTB = (1 << i);   // Turn ON only one LED
			_delay_ms(300);     // Short delay
		}
	}

	return 0;
}
