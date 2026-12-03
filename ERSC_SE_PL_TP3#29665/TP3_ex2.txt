//////////////////////////////////////////////////////////////////////////////
//
// Ficha Prática 3
//
//////////////////////////////////////////////////////////////////////////////
#include <avr/io.h>
#include <avr/interrupt.h>

#define dW digitalWrite

#define	A 13
#define	B 12
#define	C 11
#define	D 10
#define	E 9
#define	F 8
#define	G 7
#define	DP 6

#define BTN_RESET 2
#define BTN_PAUSE 3

#define TIME_START1 49911
#define TIME_START2 34286

#define PRESCALER_BITS1024 ((1 << CS12) | (1 << CS10)) // 1024 (1 Hz e 0.5 Hz)
#define PRESCALER_BITS256 ((1 << CS12)) // 256 (2 Hz)

int cnt=0;

byte lastBtnReset = 0;    // último estado lido de cada botão
byte lastBtnPause = 0;
bool paused = false;      // contagem parada (true) ou a correr

const byte digits[16] = {  // ordem dos bits: DP G F E D C B A
    0b00111111, 0b00000110, 0b01011011, 0b01001111,   // 0 1 2 3
    0b01100110, 0b01101101, 0b01111101, 0b00000111,   // 4 5 6 7
    0b01111111, 0b01101111, 0b01110111, 0b01111100,   // 8 9 A b
    0b00111001, 0b01011110, 0b01111001, 0b01110001    // C d E F
};

void write2Display(int num) {

    byte segs = (num < 0 || num > 9) ? 0b01000000 : digits[num];

    byte pb = 0, pd = 0;

    for (byte i = 0; i < 6; i++){ // A..F -> PB5..PB0 (ordem invertida)
        if (segs & (1 << i)) pb |= (1 << (5 -i));
    }

    if (segs & 0x40) pd |= (1 << PD7); // G  -> PD7
    if (segs & 0x80) pd |= (1 << PD6); // DP -> PD6

    PORTB = (PORTB & ~0x3F) | pb; // só mexe em PB5..PB0
    PORTD = (PORTD & ~0xC0) | pd; // só mexe em PD7, PD6
}

/*
    Clock = 16 MHz
    Prescaler = 1024

    Frequencia = 1 Hz
    16 000 000 / 1024 * 1 = 15625 -> 1/15 625 = 64 us
    2^16 = 65536 <- tick em que da overflow
    65536 - 15625 = 49911 <- TCNT1 inicial, ao fim do 49911 ticks da overflow

    Frequencia = 2 Hz -> 1/2=0.5
    16 000 000 / 256 * 0.5 = 31250 -> 1/31250 = 32 us
    65536 - 31250 = 34286 <- TCNT1 inicial, ao fim do 34286 ticks da overflow

    Frequencia = 0.5 Hz -> 1/0.5=2
    16 000 000 / 1024 * 2 = 31250 -> 1/31250 = 32 us
    65536 - 31250 = 34286 <- TCNT1 inicial, ao fim do 34286 ticks da overflow
 */

void initTimer1Int() {     	// Configuração da interrupção associada ao timer 1
    cli();    	// Turn off global interrupts

    TCCR1A = 0x00; // Normal Mode
    TCCR1B = 0x00;

    TCNT1 = TIME_START2;

    TIFR1  = (1 << TOV1); // limpa flag pendente (escrever 1)

    TIMSK1 |= (1 << TOIE1); // TOIE1 = 1: interrupção de overflow
    TCCR1B |= PRESCALER_BITS256; // CS12:0 = 101 -> prescaler 1024 (arranca)

    sei();      	// Turn on global interrupts
}

ISR(TIMER1_OVF_vect){
    TCNT1 = TIME_START2; // 1hz = TIME_START1 | 2hz e 0.5hz = TIME_START2
    cnt = (cnt + 1) & 0x0F;
}

void setup() {				// Função de Inicialização
    Serial.begin(9600);		// Serial Port Baud Rate = 9600 bps

    DDRB |= 0x3F; // PB5..PB0 como saída (pinos 13..8)
    DDRD |= 0xC0; // PD7, PD6 como saída (pinos 7, 6)

    initTimer1Int();
}

void loop() {				// Loop de Controlo

    write2Display(cnt);
}