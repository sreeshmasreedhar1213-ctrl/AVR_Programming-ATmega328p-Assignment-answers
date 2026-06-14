/*
 * Servo motor_adc.c
 *
 * Created: 13-06-2026 13:43:47
 * Author : ashwi
 */ 

#include <avr/io.h>

// ---------- Read ADC (Potentiometer) ----------
int readADC()
{
	ADMUX = (1 << REFS0);          // AVCC reference, ADC0 selected
	ADCSRA |= (1 << ADSC);         // Start conversion

	while (ADCSRA & (1 << ADSC));  // Wait for conversion

	return ADC;                    // 10-bit value (0–1023)
}

// ---------- Map ADC to Servo Pulse ----------
void setServoPosition(int adcValue)
{
	// Map 0–1023 ? 1000–2000 microseconds
	int pulse = 1000 + ((adcValue * 1000) / 1023);

	// Convert microseconds to Timer1 counts (prescaler 8, 1MHz tick)
	OCR1A = pulse;
}

int main(void)
{
	// Servo pin (PB1 / OC1A) as output
	DDRB |= (1 << PB1);

	// ---------- ADC Setup ----------
	ADMUX |= (1 << REFS0); // AVCC reference
	ADCSRA |= (1 << ADEN)  // Enable ADC
	| (1 << ADPS2) | (1 << ADPS1); // prescaler

	// ---------- Timer1 Setup (Phase Correct PWM) ----------
	TCCR1A |= (1 << COM1A1);   // Non-inverting mode
	TCCR1A |= (1 << WGM11);    // Phase correct PWM 10-bit mode
	TCCR1B |= (1 << WGM13);    // Top = ICR1

	TCCR1B |= (1 << CS11);     // Prescaler = 8

	// Set 20ms period for 50Hz servo
	ICR1 = 19999;

	while (1)
	{
		int value = readADC();        // Read potentiometer
		setServoPosition(value);      // Move servo
	}
}

