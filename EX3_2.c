

// Normal mode (using delay)

while (1) {
	PORTB ^= (1 << PB5); // Toggle LED
	_delay_ms(100); // LED on for 0.1s
	PORTB ^= (1 << PB5); // Turn LED off
	_delay_ms(900); // Wait 
}

