//////////////////////////////////////////////////////////////////////////////
//
// Ficha Prática 2 ex.6
//
//////////////////////////////////////////////////////////////////////////////

#include <avr/interrupt.h>

#define Led 13
#define Btn0 2
#define Btn1 3

// Contadores de pressoes de cada botao
volatile unsigned int cnt0;
volatile unsigned int cnt1;

// Flags de evento onde as ISR sinalizam ao loop() que houve uma pressao
volatile bool btn0Evt = false;
volatile bool btn1Evt = false;

// Configuracao das interrupcoes externas INT0 e INT1
void initExternalInt(){

    noInterrupts(); // desliga as interrupcoes globais durante a configuracao

    // EICRA define o tipo de evento que gera a interrupcao.
    bitWrite(EICRA, ISC01, 1); // INT0 flanco ascendente
    bitWrite(EICRA, ISC00, 1);
    bitWrite(EICRA, ISC11, 1); // INT1 flanco ascendente
    bitWrite(EICRA, ISC10, 1);

    // EIFR: limpa flags de interrupcao pendentes,
    // evitando uma interrupcao falsa logo que forem ativadas
    bitWrite(EIFR, INTF0, 1);
    bitWrite(EIFR, INTF1, 1);

    bitWrite(EIMSK, INT0, 1); // ativa a interrupcao INTO
    bitWrite(EIMSK, INT1, 1); // ativa a interrupcao INT1

    interrupts(); //volta a ligar as interrupcoes globais
}

ISR(INT0_vect) { // Rotina de servico da BTN0
    digitalWrite(Led,HIGH);
    cnt0++;
    btn0Evt = true;
}

ISR(INT1_vect) { // Rotina de servico da BTN1
    digitalWrite(Led,LOW);
    cnt1++;
    btn1Evt = true;
}

void setup() { 				// Função de Inicialização

    Serial.begin(9600);		// Serial Port Baud Rate = 9600 bps

    pinMode(Led, OUTPUT);
    pinMode(Btn0,INPUT);
    pinMode(Btn1, INPUT);

    initExternalInt(); // a partir daqui os botões geram interrupções
}

void loop() { 				// Loop de Controlo

    if (btn0Evt) {
        btn0Evt = false;
        Serial.print("cnt0 = ");
        Serial.println(cnt0);
    }

    if (btn1Evt) {
        btn1Evt = false;
        Serial.print("cnt1 = ");
        Serial.println(cnt1);
    }
}


