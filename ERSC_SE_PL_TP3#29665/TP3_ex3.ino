//////////////////////////////////////////////////////////////////////////////
// Ficha Prática 3 exercicio 3
//////////////////////////////////////////////////////////////////////////////
#include <avr/io.h>
#include <avr/interrupt.h>

#define TIME_START 49911

// semáforo 1: vermelho (pino 13)
#define R1 (1 << PB5)
// semáforo 1: amarelo  (pino 12)
#define Y1 (1 << PB4)
// semáforo 1: verde  (pino 11)
#define G1 (1 << PB3)
// semáforo 2: vermelho  (pino 10)
#define R2 (1 << PB2)
// semáforo 2: amarelo  (pino 9)
#define Y2 (1 << PB1)
// semáforo 2: verde  (pino 8)
#define G2 (1 << PB0)

const byte lights[4] = {
    G1 | R2, // 0: S1 verde,    S2 vermelho
    Y1 | R2, // 1: S1 amarelo,    S2 vermelho
    R1 | G2, // 2: S1 vermelho,    S2 verde
    R1 | Y2, // 3: S1 vermelho,    S2 amarelo
};

const byte duration[4] = { 4, 1, 4, 1 }; // segundos de cada estado

volatile byte state = 0; // estado atual (volatile: alterado na ISR
volatile byte remaining = 4; // segundos que faltam para mudar de estado

/*
    Clock = 16 MHz
    Prescaler = 1024

    Frequencia = 1 Hz
    16 000 000 / 1024 * 1 = 15625 -> 1/15 625 = 64 us
    2^16 = 65536 <- tick em que da overflow
    65536 - 15625 = 49911 <- TCNT1 inicial, ao fim do 49911 ticks da overflow
 */
void initTimer1Int(){
    cli(); // desliga interrupções globais

    TCCR1A = 0x00; // Normal Mode
    TCCR1B = 0x00; // timer parado

    TCNT1 = TIME_START; // 49911

    TIFR1 = (1 << TOV1); // limpa flag
    TIMSK1 |= (1 << TOIE1); // interrupt do overflow
    TCCR1B |= (1 << CS12) | (1 << CS10); //prescaler 1024

    sei(); // liga interrupções globais
}

ISR(TIMER1_OVF_vect){

    TCNT1 = TIME_START; // reload do proximo overflow

    remaining--;
    if (remaining == 0) { //acabou o tempo deste estado
        state = (state + 1) & 0x03; // 0 -> 1 -> 2 -> 3 -> 0 ...
        remaining = duration[state];
        PORTB = (PORTB & ~0x3F) | lights[state]; // atualiza os LEDs
    }
}

void setup() { 	// Função de Inicialização
    DDRB |= 0x3F; // PB5..PB0 como saída (pinos 13..8)
    PORTB = (PORTB & ~0x3F) | lights[0]; // estado inicial: S1 verde, S2 vermelho
    remaining = duration[0];

    initTimer1Int();
}

void loop() {	// Loop de Controlo


}