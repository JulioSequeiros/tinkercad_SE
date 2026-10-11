//////////////////////////////////////////////////////////////////////////////
// Ficha Prática 2 - Ex.4
//////////////////////////////////////////////////////////////////////////////

#include <avr/interrupt.h>

#define Led 13 // PB5
#define Btn 2 // PD2 -> INT0

volatile int cnt;
volatile bool flag = false; // indica ao loop() que houve uma pressao

void UpdateLed() {
    digitalWrite(Led, (cnt % 2 == 1) ? HIGH : LOW);
}

void initExternalInt() { // Configuração das interrupcoes externas

    noInterrupts(); // Desliga as interrupcoes globais

    // INT0 por flanco ascendente (LOW -> HIGH): ISC01 = 1, ISC00 = 1
    bitWrite(EICRA, ISC01, 1);
    bitWrite(EICRA, ISC00, 1);

    bitWrite(EIFR, INTF0, 1); // limpa flag pendente (escreve-se 1 para limpar)
    bitWrite(EIMSK, INT0, 1); // ativa a interrupção INTO

    interrupts(); // Liga as interrupcoes globais
}

ISR(INT0_vect) { // Rotina de servico da INT0 (pino 2)
    cnt++;
    flag = true;
}

void setup() {
    Serial.begin(9600);

    pinMode(Led, OUTPUT);
    pinMode(Btn, INPUT);

    UpdateLed();
    Serial.println(cnt);

    initExternalInt();
}

void loop(){
    if (flag) {
        flag = false;
        UpdateLed(); // ímpar = ON, par = OFF
        Serial.println(cnt);
    }
}