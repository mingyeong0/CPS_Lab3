
#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>
#include <avr/sleep.h>

void setupTimer1() {
	TCCR1B |= (1 << WGM12); // Set CTC mode
	OCR1A = 15624; // 16MHz/1024 = 15625 ticks per second	
	TIMSK1 |= (1 << OCIE1A); // Timer1 compare interrupt
	TCCR1B |= (1 << CS12) | (1 << CS10); // start
}

ISR(TIMER1_COMPA_vect) {

}

int main(void) {
	DDRB |= (1 << PB5); // LED - output
	
	set_sleep_mode(SLEEP_MODE_IDLE);
	
	sei();  // global interrupts
	
	setupTimer1();
	
	while (1) {
		sleep_mode(); // Go to sleep
		
		// MCU wakes up here on Timer1 Compare Match interrupt
		PORTB ^= (1 << PB5); // Toggle LED
		_delay_ms(100); // LED on for 0.1s
		PORTB ^= (1 << PB5); // Turn LED off
	}
}
