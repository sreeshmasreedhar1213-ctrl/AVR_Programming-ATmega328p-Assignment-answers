/*
 * DC motor_pwm.c
 *
 * Created: 13-06-2026 14:01:20
 * Author : ashwi
 */ 

#include <avr/io.h>

// ---------- Read ADC (Potentiometer) ----------
int readADC()
{
	ADMUX = (1 << REFS0);          // AVCC reference, ADC0
	ADCSRA |= (1 << ADSC);         // Start conversion

	while (ADCSRA & (1 << ADSC)); // Wait

	return ADC;                    // 10-bit value (0–1023)
}

// ---------- Map ADC to PWM ----------
void setMotorSpeed(int adcValue)
{
	OCR0A = adcValue / 4;   // convert 0–1023 ? 0–255
}

int main(void)
{
	// PWM pin OC0A (PD6) output
	DDRD |= (1 << PD6);

	// ---------- ADC Setup ----------
	ADMUX |= (1 << REFS0); // AVCC reference
	ADCSRA |= (1 << ADEN)  // enable ADC
	| (1 << ADPS2) | (1 << ADPS1); // prescaler

	// ---------- Timer0 Fast PWM ----------
	TCCR0A |= (1 << WGM00) | (1 << WGM01); // Fast PWM
	TCCR0A |= (1 << COM0A1);               // non-inverting
	TCCR0B |= (1 << CS01) | (1 << CS00);   // prescaler 64

	while (1)
	{
		int value = readADC();        // read potentiometer
		setMotorSpeed(value);         // control motor speed
	}
}
