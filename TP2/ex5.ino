//////////////////////////////////////////////////////////////////////////////
//
// Ficha Prática 2 7 Seg. Display
//
// A - Protótipos das funções Arduino C a utilizar para efectuar Digital I/O:
//   void pinMode(int pin_ID, bool INPUT/OUTPUT) - define a direcção do fluxo INPUT/OUTPUT
//   void digitalWrite(int pin_ID, bool LOW/HIGH)- escreve na porta digital pin_ID o valor LOW/HIGH
//   int digitalRead(int pin_ID) - lê o valor lógico (LOW/HIGH) da porta digital pin_ID
//
// B - Datasheet do ATMEGA328
//  http://ww1.microchip.com/downloads/en/devicedoc/atmel-42735-8-bit-avr-microcontroller-atmega328-328p_datasheet.pdf
//
//////////////////////////////////////////////////////////////////////////////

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
#define	Btn1 2 // PD2 -> INT0
#define	Btn2 3 // PD3 -> INT1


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

// Pinos pela mesma ordem dos bits (bit 0 = A ... bit 7 = DP)
const int segPins[8] = {A, B, C, D, E, F, G, DP};

int cnt;

volatile bool paused = false; // Contagem parada (true) ou a correr (false)
volatile bool resetReq = false; // pedido de reset (INT0)
volatile bool toggleReq = false; // pedido de pausa/retoma (INT1)

// Instante (ms) do último incremento do cnt
unsigned long previousMillis = 0;
const unsigned long interval = 1000;    // 1 segundo

void num2Display(char num){ // Escreve o digito num (0-9) no display

    byte segs;

    if (num < 0 || num > 9)
    segs = 0b01000000; // fora do intervalo -> so o segmento G
    else
    segs = digits[num]; // padrao de segmentos do digito

    for (int i = 0; i < 8; i++) {
        //dw(pino,HIGH) coloca a 1 o bit no registo PORTx (seg ON)
        //dw(pino,LOW) coloca a 0 o bit no registo PORTx (seg OFF)
        dW(segPins[i], (segs >> i) & 1 ? HIGH : LOW);
    }
    //  A..F -> pinos 13..8 -> bits PB5..PB0 do registo PORTB
    //  G, DP -> pinos 7, 6 -> bits PD7, PD6 do registo PORTD
}

void initExternalInt() {

    noInterrupts();

    bitWrite(EICRA, ISC01, 1); // INT0 flanco ascendente
    bitWrite(EICRA, ISC00, 1);
    bitWrite(EICRA, ISC11, 1); // INT1 flanco ascendente
    bitWrite(EICRA, ISC10, 1);

    bitWrite(EIFR, INTF0, 1); // limpa flag pendente (escreve-se 1 para limpar)
    bitWrite(EIFR, INTF1, 1); // limpa flag pendente (escreve-se 1 para limpar)

    bitWrite(EIMSK, INT0, 1); // ativa a interrupcao INTO e INT1
    bitWrite(EIMSK, INT1, 1);

    interrupts();
}

ISR(INT0_vect) { //botao esquerdo
    resetReq = true;
}

ISR(INT1_vect) { // botao direito
    toggleReq = true;;
}

void setup(){ 				// Função de Inicialização
    Serial.begin(9600);		// Serial Port Baud Rate = 9600 bps

    pinMode(Btn1, INPUT); // coloca a 0 o bit 2 do registo DDRD (PD2 como INPUT)
    pinMode(Btn2, INPUT); // coloca a 0 o bit 3 do registo DDRD (PD3 como INPUT)

    for (int i = 0; i < 8; i++) {
        pinMode(segPins[i], OUTPUT); // coloca a 1 o bit no registo DDRx
        // pinos 13..8 -> bits do DDRB = 0b00111111
        // pinos 7, 6 -> bits do DDRD = 0b11000000
    }

    num2Display(cnt);
    initExternalInt();
}

void loop(){ 				// Loop de Controlo

    if (resetReq) {
        resetReq = false;
        cnt = 0;
        previousMillis = millis();
        num2Display(cnt);
        Serial.println(cnt);
    }

    if (toggleReq) {
        toggleReq = false;
        paused = !paused;
        previousMillis = millis();
    }

    // a cada 1 s incrementa o cnt (só se não estiver em pausa)
    if (!paused && millis() - previousMillis >= interval) {
        previousMillis += interval;
        cnt++;
        num2Display(cnt);
        Serial.println(cnt);
    }

//      ex 3.3
//    num2Display(cnt);
//    delay(1000);
//    cnt++;

}


