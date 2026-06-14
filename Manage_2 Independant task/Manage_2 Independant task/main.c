/*
 * Manage_2 Independant task.c
 *
 * Created: 13-06-2026 13:14:28
 * Author : ashwi
 */ 

#include <avr/io.h>
#include <avr/interrupt.h>

volatile int timer1_count = 0;
volatile int timer2_count = 0;

// Timer1 Compare Match ISR
ISR(TIMER1_COMPA_vect)
{
	timer1_count++;

	if (timer1_count >= 2)      // 2 × 1 second = 2 seconds
	{
		PORTB ^= (1 << PB1);    // Toggle Status LED
		timer1_count = 0;
	}
}

// Timer2 Compare Match ISR
ISR(TIMER2_COMPA_vect)
{
	timer2_count++;

	if (timer2_count >= 50)     // 50 × 10 ms = 500 ms
	{
		PORTB ^= (1 << PB2);    // Toggle Heartbeat LED
		timer2_count = 0;
	}
}

int main(void)
{
	// Set PB1 and PB2 as outputs
	DDRB |= (1 << PB1) | (1 << PB2);

	// ---------- Timer1 ----------
	// CTC Mode
	TCCR1B |= (1 << WGM12);

	// Prescaler = 256
	TCCR1B |= (1 << CS12);

	// Compare value for 1 second
	OCR1A = 31249;

	// Enable Timer1 Compare Match Interrupt
	TIMSK1 |= (1 << OCIE1A);

	// ---------- Timer2 ----------
	// CTC Mode
	TCCR2A |= (1 << WGM21);

	// Prescaler = 1024
	TCCR2B |= (1 << CS22) | (1 << CS21) | (1 << CS20);

	// Compare value for about 10 ms
	OCR2A = 78;

	// Enable Timer2 Compare Match Interrupt
	TIMSK2 |= (1 << OCIE2A);

	// Enable Global Interrupts
	sei();

	while (1)
	{
		// Main loop does nothing
		// LEDs are controlled by interrupts
	}

	return 0;
}

