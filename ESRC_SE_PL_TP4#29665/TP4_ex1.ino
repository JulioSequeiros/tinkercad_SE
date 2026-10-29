//////////////////////////////////////////////////////////////////////////////
// Ficha Prática 4 ex1 - Moore
//////////////////////////////////////////////////////////////////////////////
#include <avr/io.h>
#include <avr/interrupt.h>

#define LEDR PB5
#define LEDG PB4
#define BTN PD2

/*
    Clock = 16 MHz
    Prescaler = 1024

    Frequencia = 1 Hz
    16 000 000 / 1024 * 1 = 15625 -> 1/15 625 = 64 us
    2^16 = 65536 <- tick em que da overflow
    65536 - 15625 = 49911 <- TCNT1 inicial, ao fim do 49911 ticks da overflow
*/
#define TCNT1_PRELOAD 49911

enum state {ST_OFF, ST_ON, ST_WARN};
state Estado;

volatile unsigned int EVENT_BTN = 0;
volatile unsigned int SEGUNDOS = 0;

void setup() { 	// Função de Inicialização
    // Porta serie para debug
    Serial.begin(9600);
    cli();   //  Turn off global interrupts

    DDRB |= (1 << LEDR) | (1 << LEDG); // LEDS como saida
    PORTB &= ~( (1 << LEDR) | (1 << LEDG) ); //LEDS apgados
    DDRD &= ~((1 << BTN)); // botao como entrada

    EICRA |= (1 << ISC01) | (1 << ISC00); //INT0 no flanco ascendente
    EIMSK |= (1 << INT0); // ativa o INT0

    TCCR1A = 0; // TIMER1 em modo normal
    TCCR1B = 0; // timer parado
    TIMSK1 |= (1 << TOIEI1); // interrupção de overflow

    Estado = ST_OFF;
    sei();   	// Turn on global interrupts
}

void loop() {	// Loop de Controlo
    cli();
    unsigned int bnt = EVENT_BTN;
    EVENT_BTN = 0;
    sei();


}

ISR(INT0_vect) {

}

ISR(TIMER1_OVF_vect) { // Interrupt Service Routine

}
