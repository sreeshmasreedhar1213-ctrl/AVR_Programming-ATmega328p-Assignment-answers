/*
 * LM35_Cooling system.c
 *
 * Created: 13-06-2026 13:40:20
 * Author : ashwi
 */ 
#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>

unsigned char systemON = 0;

// ---------- Read LM35 Temperature ----------
int readTemperature()
{
	ADMUX = (1 << REFS0);          // AVCC reference, ADC0
	ADCSRA |= (1 << ADSC);         // Start conversion

	while (ADCSRA & (1 << ADSC));  // Wait for completion

	int adcValue = ADC;
	int temp = (adcValue * 5.0 * 100) / 1024;  // LM35 conversion

	return temp;
}

// ---------- Set Motor Speed ----------
void setMotorSpeed(int temp)
{
	if (temp < 25)
	OCR0A = 80;     // low speed
	else if (temp < 35)
	OCR0A = 150;    // medium speed
	else
	OCR0A = 255;    // high speed
}

// ---------- Button Control ----------
void checkButton()
{
	if (!(PIND & (1 << PD2)))
	{
		_delay_ms(50); // debounce

		if (!(PIND & (1 << PD2)))
		{
			systemON = !systemON;

			while (!(PIND & (1 << PD2))); // wait release
		}
	}
}

int main(void)
{
	// Motor PWM output (PD6)
	DDRD |= (1 << PD6);

	// Button input (PD2)
	DDRD &= ~(1 << PD2);
	PORTD |= (1 << PD2); // pull-up

	// ADC setup
	ADMUX |= (1 << REFS0);
	ADCSRA |= (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1);

	// Timer0 Fast PWM
	TCCR0A |= (1 << WGM00) | (1 << WGM01);
	TCCR0A |= (1 << COM0A1);
	TCCR0B |= (1 << CS01) | (1 << CS00);

	while (1)
	{
		checkButton();

		if (systemON)
		{
			int temp = readTemperature();
			setMotorSpeed(temp);
		}
		else
		{
			OCR0A = 0; // motor OFF
		}

		_delay_ms(200);
	}
}

