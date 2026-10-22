//////////////////////////////////////////////////////////////////////////////
//
// Ficha Prática 3 7 Seg. Display com Timers
//
//////////////////////////////////////////////////////////////////////////////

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

int cnt;

// Pinos pela mesma ordem dos bits (bit 0 = A ... bit 7 = DP)
const int segPins[8] = {A, B, C, D, E, F, G, DP};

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

// Último estado lido de cada botão (para detetar a transição LOW -> HIGH)
int lastBtn1State = LOW;
int lastBtn2State = LOW;

// Contagem parada (true) ou a correr (false)
bool paused = false;

// Instante (ms) do último incremento do cnt
unsigned long previousMillis = 0;
const unsigned long interval = 1000;    // 1 segundo

/*
    prescale = 64
    f= 16 mHz

    1ms = 250 ticks
    16/64= 250 kHz

    O timer 1 faz overflow aos 65336
    2^16 = 65536

 */

void myDelay(unsigned int t) { //espera t milissegundos (polling ao TOV1)

    TCCR1A = 0x00;  // Normal Operation Mode
    TCCR1B = 0x00;  // Para o timer (sem clock) enquanto configura

    // Prescaler = 64
    bitWrite(TCCR1B, CS12, 0);
    bitWrite(TCCR1B, CS11, 1);
    bitWrite(TCCR1B, CS10, 1);

    for (unsigned int i= 0; i < t; i++){
        TCNT1 = 65286;   // 65536 - 250 ticks = 1 ms
        bitWrite(TIFR1, TOV1, 1);   // limpa a flag do overflow
        while (bitRead(TIFR1, TOV1) == 0);  // espera pelo overflow
    }
    TCCR1B = 0x00;
}


void setup(){ 				// Função de Inicialização
    Serial.begin(9600);		// Serial Port Baud Rate = 9600 bps

    noInterrupts(); // Desativa todas as Interrupts

    pinMode(Btn1, INPUT); // coloca a 0 o bit 2 do registo DDRD (PD2 como INPUT)
    pinMode(Btn2, INPUT); // coloca a 0 o bit 3 do registo DDRD (PD3 como INPUT)

    for (int i = 0; i < 8; i++) {
        pinMode(segPins[i], OUTPUT); // coloca a 1 o bit no registo DDRx
        // pinos 13..8 -> bits do DDRB = 0b00111111
        // pinos 7, 6 -> bits do DDRD = 0b11000000
    }

    num2Display(cnt);
}

void loop(){
    num2Display(cnt);
    myDelay(100);
    cnt++;
}

//void loop(){ 				// Loop de Controlo
//
//    // digitalRead(Btn1) lê o bit 2 do registo PIND, digitalRead(Btn2) lê o bit 3
//    int btn1State = digitalRead(Btn1);
//    int btn2State = digitalRead(Btn2);
//
//    // Botão da esquerda (LOW -> HIGH): reset do cnt
//    if (btn1State == HIGH && lastBtn1State == LOW) {
//        cnt = 0;
//        previousMillis = millis();  // recomeça a contar 1 s a partir do reset
//        num2Display(cnt);
//        Serial.println(cnt);
//    }
//
//    // Botão da direita (LOW -> HIGH): para / retoma a contagem
//    if (btn2State == HIGH && lastBtn2State == LOW) {
//        paused = !paused;
//        previousMillis = millis();  // ao retomar, espera 1 s antes do próximo número
//    }
//
//    lastBtn1State = btn1State;
//    lastBtn2State = btn2State;
//
//    // a cada 1 s incrementa o cnt (só se não estiver em pausa)
//    if (!paused && millis() - previousMillis >= interval) {
//        previousMillis += interval;
//        num2Display(cnt);
//        myDelay(1000);
//        cnt++;
//        Serial.println(cnt);
//    }
//
//    //      ex 3.3
//    //    num2Display(cnt);
//    //    delay(1000);
//    //    cnt++;
//
//}


