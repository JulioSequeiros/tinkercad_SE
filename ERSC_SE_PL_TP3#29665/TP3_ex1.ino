//////////////////////////////////////////////////////////////////////////////
//
// Ficha Prática 3 ex1 7 Seg. Display com timers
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
#define	Btn1 2
#define	Btn2 3

const byte digits[10] = { //Segmentos de cada dígito (0-9), ordem dos bits: DP G F E D C B A
    0b00111111, // 0 -> A B C D E F
    0b00000110, // 1 -> B C
    0b01011011, // 2 -> A B D E G
    0b01001111, // 3 -> A B C D G
    0b01100110, // 4 -> B C F G
    0b01101101, // 5 -> A C D F G
    0b01111101, // 6 -> A C D E F G
    0b00000111, // 7 -> A B C
    0b01111111, // 8 -> A B C D E F G
    0b01101111  // 9 -> A B C D F G
};

int cnt=0;
byte lastBtn1 = 0;               // último estado lido de cada botão
byte lastBtn2 = 0;
bool paused = false;             // contagem parada (true) ou a correr
unsigned int elapsed = 0;        // ms desde o último incremento do cnt

// Pinos pela mesma ordem dos bits (bit 0 = A ... bit 7 = DP)
const int segPins[8] = {A, B, C, D, E, F, G, DP};

void num2Display(char num){ // Escreve o digito num (0-9) no display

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
    Prescaler = 64

    16 000 000 / 64 = 250 000 -> 1 tick = 4 us
    1ms = 1000/4 = 250 ticks

    2^16 = 65536 <- tempo em que da overflow
    65536 - 250 = 65286 <- TCNT1 inicial, ao fim do 65286 ticks da overflow

 */

void myDelay(unsigned int t){

    TCCR1A = 0x00; // Normal Mode
    TCCR1B = 0x00; // timer parado

    while (t > 0) {
        TCNT1 = 65286;
        TIFR1 = (1 << TOV1); //limpa a flag (escreve 1)

        TCCR1B |= (1 << CS11) | (1 << CS10); // CS12:0 = 011 -> prescaler 64

        while (!(TIFR1 & (1 << TOV1))); //polling ate have overflow

        TCCR1B = 0x00; //para o timer
        t--;
    }

}

void setup() 				// Função de Inicialização
{
    DDRB |= 0x3F;
    DDRD |= 0xC0;

    DDRD &= ~((1 << PD2) | (1 << PD3)); // PD2, PD3 como entrada (botoes)

    cli();                  // ex 1.2: SREG.I = 0 -> nenhuma ISR corre (so polling)

    // O simulador do Tinkercad so levanta o TOV1 com TOIE1 = 1.
    // Com o cli() acima a interrupcao nunca e executada, so a flag e usada.
    TIMSK1 |= (1 << TOIE1);

    num2Display(cnt); // mostrar o 0 logo no arranque
}

void loop() 				// Loop de Controlo
{
    byte btn1 = (PIND >> PD2) & 1; // lê o bit PD2 do registo PIND
    byte btn2 = (PIND >> PD3) & 1; // lê o bit PD3 do registo PIND

    if (btn1 && !lastBtn1) { //LOW -> HIGH : reset
    cnt = 0;
    elapsed = 0;
    num2Display(cnt);
}
    if (btn2 && !lastBtn2){ // LOW -> HIGH : pausa / retoma
    paused = !paused;
    elapsed = 0;
}
    lastBtn1 = btn1;
    lastBtn2 = btn2;

    // Fatias de 10 ms: os botoes sao lidos 100x por segundo (nenhum clique se perde).
    // O elapsed acumula as fatias e so incrementa o cnt aos 1000 ms.
    myDelay(10);

    if (!paused){
        elapsed += 10;
        if (elapsed >= 1000) { // passou 1s
        elapsed = 0;
        cnt++;
        num2Display(cnt);
    }
}
}