#include <avr/io.h>
#include <avr/interrupt.h>
#include <avr/sleep.h>

volatile uint8_t led_on = 0;

void setupTimer0() {
	TCCR0A |= (1 << WGM01); // CTC mode
	OCR0A = 155; // Adjust for ~10ms with prescaler 64
	TCCR0B |= (1 << CS01) | (1 << CS00); // Prescaler 64
	TIMSK0 |= (1 << OCIE0A); // Timer0 compare interrupt
}

ISR(TIMER0_COMPA_vect) {
	static uint8_t count = 0;
	if (led_on && ++count >= 10) { // ~100ms reached
		PORTB &= ~(1 << PB5); // LED off
		led_on = 0;
		count = 0;
	}
}

ISR(TIMER1_COMPA_vect) {
	// Wake up the MCU , LED on
	led_on = 1;
	PORTB |= (1 << PB5);
}

int main(void) {
	DDRB |= (1 << PB5); // LED - output
	set_sleep_mode(SLEEP_MODE_IDLE);
	sei(); // global interrupts
	
	setupTimer1(); // Init Timer1 (1s)
	setupTimer0(); // Init Timer0 (~10ms)
	
	while (1) {
		sleep_mode();
	}
}

