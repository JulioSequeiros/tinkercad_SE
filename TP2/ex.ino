//////////////////////////////////////////////////////////////////////////////
// Ficha Prática 1 - Introdução ATMEGA (IO Digitais)
//////////////////////////////////////////////////////////////////////////////

// Pinos ARDUINO
// Os pinos 8 a 13 do Arduino pertencem ao "porto B" do ATmega328P.
// Cada pino corresponde a um bit (PB0 a PB5) dos registos do porto B:
//   Pino 13 = PB5 | Pino 12 = PB4 | Pino 11 = PB3  (LEDs)
//   Pino  8 = PB0 | Pino  9 = PB1 | Pino 10 = PB2  (Botões)
//
// Registos usados:
//   DDRB  - diz se cada pino é ENTRADA (0) ou SAÍDA (1)
//   PORTB - liga (1) ou desliga (0) um pino que seja saída
//   PINB  - lê se um pino de entrada está a 1 ou a 0
#define Led1 13	// LED1 pin
#define Led2 12	// LED2 pin
#define Led3 11	// LED3 pin
#define Btn1 8	// BTN1 pin
#define Btn2 9	// BTN2 pin
#define Btn3 10	// BTN3 pin

// Pressed buton (1, 2 ou 3)
// Nr of active LEDs
int BtnNumber;

// Serial print counter value
int Cnt;

void setup() { 	// Função de Inicialização
    // Porta serie para debug
    Serial.begin(9600);

    // LEDs initialization
    LedsInit();

    // Butons initialization
    BtnsInit();

}

void loop() {	// Loop de Controlo

    BtnNumber = ReadButons();
    UpdateLeds(BtnNumber);

    // Alinea 4
    delay(1000); // pauses the program for 1 seconds
    Cnt++;
    Serial.println(Cnt);

}


////////////////////////////////////////////////////////////////
//  LedsInit - Set led pins as output
////////////////////////////////////////////////////////////////
//  pinMode(pino, OUTPUT) põe o bit do pino a 1 no registo DDRB
//  (1 = saída). Os LEDs estão em PB5, PB4 e PB3, por isso:
//      DDRB = 00111000
////////////////////////////////////////////////////////////////
void LedsInit() {
    pinMode(Led1, OUTPUT);
    pinMode(Led2, OUTPUT);
    pinMode(Led3, OUTPUT);
}

////////////////////////////////////////////////////////////////
//  BtnsInit - Set buton pins as input
////////////////////////////////////////////////////////////////
//  pinMode(pino, INPUT) põe o bit do pino a 0 no registo DDRB
//  (0 = entrada). Os botões estão em PB0, PB1 e PB2, por isso
//  esses 3 bits ficam a 0. O PORTB também fica a 0 nesses bits
//  (sem resistência pull-up interna).
//  Com INPUT_PULLUP esses bits do PORTB ficariam a 1.
////////////////////////////////////////////////////////////////
void BtnsInit() {
    pinMode(Btn1, INPUT);
    pinMode(Btn2, INPUT);
    pinMode(Btn3, INPUT);
}

////////////////////////////////////////////////////////////////
//  ReadButons - Read butons state
////////////////////////////////////////////////////////////////
//  digitalRead(pino) consulta o bit do botão no registo PINB:
//  1 = botão premido, 0 = botão solto.
//  Btn1 = bit 0 (PB0), Btn2 = bit 1 (PB1), Btn3 = bit 2 (PB2).
//  Devolve 3, 2 ou 1 (o botão 3 tem prioridade) ou 0 se nenhum.
////////////////////////////////////////////////////////////////
int ReadButons() {
    // Botão 3 tem prioridade (acende 3 LEDs), depois 2, depois 1
    if (digitalRead(Btn3) == HIGH) return 3;
    if (digitalRead(Btn2) == HIGH) return 2;
    if (digitalRead(Btn1) == HIGH) return 1;
    return 0;
}


////////////////////////////////////////////////////////////////
//  UpdateLeds - Update LEDs state
////////////////////////////////////////////////////////////////
//  digitalWrite(pino, HIGH) põe o bit do pino a 1 no registo PORTB
//  (LED aceso); digitalWrite(pino, LOW) põe a 0 (LED apagado).
//  Led1 = bit 5 (PB5), Led2 = bit 4 (PB4), Led3 = bit 3 (PB3).
//
//  LEDs acesos | PORTB bits 5,4,3
//       0      |   000
//       1      |   100
//       2      |   110
//       3      |   111
////////////////////////////////////////////////////////////////
void UpdateLeds(int NumLEDsOn) {
    digitalWrite(Led1, NumLEDsOn >= 1 ? HIGH : LOW);
    digitalWrite(Led2, NumLEDsOn >= 2 ? HIGH : LOW);
    digitalWrite(Led3, NumLEDsOn >= 3 ? HIGH : LOW);
}