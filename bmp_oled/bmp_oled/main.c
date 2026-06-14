/*
 * bmp_oled.c
 *
 * Created: 13-06-2026 14:04:46
 * Author : ashwi
 */ 
#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>

// ---------------- I2C BASIC FUNCTIONS ----------------
void i2c_init() { }

void i2c_start() { }

void i2c_stop() { }

void i2c_write(char data) { }

// ---------------- OLED FUNCTIONS ----------------
void oled_init() { }

void oled_clear() { }

void oled_print(char *str) { }

// ---------------- BMP280 READ ----------------
int bmp280_read_temp()
{
	int raw_temp = 2500;  // dummy value for concept

	// Normally: read calibration + registers via I2C
	// convert raw ? Celsius

	int temp_c = raw_temp / 100;

	return temp_c;
}

// ---------------- MAIN ----------------
int main(void)
{
	char buffer[20];
	int temp;

	i2c_init();
	oled_init();

	while (1)
	{
		temp = bmp280_read_temp();

		oled_clear();

		// format string manually (simple)
		buffer[0] = 'T';
		buffer[1] = 'e';
		buffer[2] = 'm';
		buffer[3] = 'p';
		buffer[4] = ':';
		buffer[5] = ' ';

		buffer[6] = (temp / 10) + '0';
		buffer[7] = (temp % 10) + '0';
		buffer[8] = 'C';
		buffer[9] = '\0';

		oled_print(buffer);

		_delay_ms(2000);
	}
}

