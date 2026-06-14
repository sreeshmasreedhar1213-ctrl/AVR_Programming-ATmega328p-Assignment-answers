/*
 * Toggle LED.c
 *
 * Created: 13-06-2026 12:21:13
 * Author : ashwi
 */ 
#define F_CPU 16000000
#include <avr/io.h>
#include <util/delay.h>

int main(void)
{
	// Set PD5 as output
	DDRD |= (1 << PD5);

	while (1)
	{
		// Turn LED ON
		PORTD |= (1 << PD5);
		_delay_ms(3000);   // Wait for 3 seconds

		// Turn LED OFF
		PORTD &= ~(1 << PD5);
		_delay_ms(5000);   // Wait for 5 seconds
	}

	return 0;
}
