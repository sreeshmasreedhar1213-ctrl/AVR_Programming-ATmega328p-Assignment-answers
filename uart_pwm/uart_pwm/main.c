/*
 * uart_pwm.c
 *
 * Created: 13-06-2026 13:58:31
 * Author : ashwi
 */ 
#define F_CPU 16000000UL
#include <avr/io.h>
#include <string.h>
#include <stdlib.h>
#include <util/delay.h>

// ---------- UART ----------
void uart_init()
{
	UBRR0H = 0;
	UBRR0L = 103;  // 9600 baud @ 16MHz

	UCSR0B = (1 << RXEN0) | (1 << TXEN0);
	UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
}

char uart_read()
{
	while (!(UCSR0A & (1 << RXC0)));
	return UDR0;
}

void uart_write(char c)
{
	while (!(UCSR0A & (1 << UDRE0)));
	UDR0 = c;
}

void uart_print(char *str)
{
	while (*str)
	uart_write(*str++);
}

// ---------- PWM ----------
void pwm_init()
{
	DDRD |= (1 << PD6); // OC0A output

	// Fast PWM, non-inverting
	TCCR0A |= (1 << WGM00) | (1 << WGM01);
	TCCR0A |= (1 << COM0A1);

	TCCR0B |= (1 << CS01) | (1 << CS00); // prescaler 64
}

void set_pwm(int value)
{
	OCR0A = value; // 0–255
}

// ---------- MAIN ----------
int main(void)
{
	char cmd[20];
	int i = 0;

	uart_init();
	pwm_init();

	set_pwm(0);

	uart_print("System Ready\r\n");

	while (1)
	{
		char c = uart_read();

		if (c == '\r' || c == '\n')
		{
			cmd[i] = '\0';
			i = 0;

			// ON command
			if (strcmp(cmd, "ON") == 0)
			{
				set_pwm(255);
				uart_print("LED is now ON\r\n");
			}

			// OFF command
			else if (strcmp(cmd, "OFF") == 0)
			{
				set_pwm(0);
				uart_print("LED is now OFF\r\n");
			}

			// Brightness (0–100)
			else
			{
				int val = atoi(cmd);

				if (val >= 0 && val <= 100)
				{
					int pwm = (val * 255) / 100;
					set_pwm(pwm);

					uart_print("Brightness set to ");
					uart_write(cmd[0]);
					uart_print("%\r\n");
				}
			}
		}
		else
		{
			cmd[i++] = c;
		}
	}
}

