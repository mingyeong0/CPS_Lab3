#define F_CPU 16000000UL
#include <avr/io.h>
#include <avr/interrupt.h>
#include <avr/sleep.h>
#include <util/delay.h>

void ADC_init() {
	ADMUX = (1 << REFS0);           // AVcc reference, ADC0
	ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1); // Enable ADC, prescaler 64
}

uint16_t ADC_read() {
	ADCSRA |= (1 << ADSC);          // Start conversion
	while (ADCSRA & (1 << ADSC));   // Wait until done
	return ADC;
}

ISR(INT0_vect) {
}

int main(void) {

	DDRB |= (1 << PB5);             // LED - output
	
	EICRA |= (1 << ISC01);          // Falling edge on INT0
	EIMSK |= (1 << INT0);           // Enable INT0

	ADC_init();

	set_sleep_mode(SLEEP_MODE_PWR_DOWN);
	sei();

	while (1) {

		sleep_mode();               // <-- MCU sleeps deeply here

		uint16_t value = ADC_read(); 

		PORTB |= (1 << PB5);
		_delay_ms(100);
		PORTB &= ~(1 << PB5);
	}
}
