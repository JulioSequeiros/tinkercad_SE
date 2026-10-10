//////////////////////////////////////////////////////////////////////////////
// Ficha Prática 1 - Introdução ATMEGA (IO Digitais)
//////////////////////////////////////////////////////////////////////////////

// Pinos ARDUINO
#define Led1 13	// Pino do LED1 PB5
#define Led2 12	// Pino do LED2 PB4
#define Led3 11	// Pino do LED3 PB3
#define Btn1 8	// Pino do BTN1 PB0
#define Btn2 9	// Pino do BTN2 PB1
#define Btn3 10	// Pino do BTN3 PB2

// Botão pressionado (1, 2 ou 3)
// Nº de LEDs ativos
int BtnNumber;

// Valor do contador impresso na porta série
int Cnt;

// Instante (ms) do ultimo envio pela porta serie
unsigned long PreviousMillis = 0;

// Intervalo entre envios pela porta serie (5 segundos)
const unsigned long Interval = 5000;

////////////////////////////////////////////////////////////////
//  LedsInit - Configura os pinos dos LEDs como outputs utilizando
//  os registo de DDRx, a que permite defir os bits do pinos 13(PB5), 12(PB4) e 11(PB3) a 1 (OUTPUT)
////////////////////////////////////////////////////////////////
void LedsInit() {
    pinMode(Led1, OUTPUT);
    pinMode(Led2, OUTPUT);
    pinMode(Led3, OUTPUT);
    Serial.print("DDRx  = "); Serial.println(DDRB, BIN);
}

////////////////////////////////////////////////////////////////
//  BtnsInit - Configura os pinos dos botões como outputs utilizando
//  os registo de DDRx, a que permite defir os bits dos pinos 8(PB0), 9(PB1) e 10(PB2) a 0 (INPUT)
////////////////////////////////////////////////////////////////
void BtnsInit() {
    pinMode(Btn1, INPUT);
    pinMode(Btn2, INPUT);
    pinMode(Btn3, INPUT);
}

////////////////////////////////////////////////////////////////
//  ReadButons - Lê os botões e devolve qual está pressionado (1, 2 ou 3),
//  ou 0 se nenhum estiver pressionado, utiliza os reigisto PINx que permite
//  a leitura dos bits dos pinos 8(PB0), 9(PB1) e 10(PB2)
////////////////////////////////////////////////////////////////
int ReadButons() {
    if (digitalRead(Btn3) == HIGH) return 3;
    if (digitalRead(Btn2) == HIGH) return 2;
    if (digitalRead(Btn1) == HIGH) return 1;
    return 0;
}

////////////////////////////////////////////////////////////////
//  UpdateLeds - Acende o número de LEDs indicado e apaga os restantes
//  digitalWrite(pino, HIGH) coloca a 1 o bit no registo PORTx (ON)
//  digitalWrite(pino, LOW)  coloca a 0 o bit no registo PORTx (OFF)
//  alternando os valores dos bits nos pinos do PB5, PB4 e PB3.
////////////////////////////////////////////////////////////////
void UpdateLeds(int NumLEDsOn) {
    digitalWrite(Led1, NumLEDsOn >= 1 ? HIGH : LOW); // btn1 -> 100 | acende so o led do pino 13 (PB5)
    digitalWrite(Led2, NumLEDsOn >= 2 ? HIGH : LOW); // btn2 -> 110 | acende os leds dos pinos 13 (PB5) e 12 (PB5)
    digitalWrite(Led3, NumLEDsOn >= 3 ? HIGH : LOW); // btn3 -> 111 | acende os leds dos pinos 11 (PB3),12 (PB4) e 13 (PB5)
}

void setup() { 	// Função de Inicialização
    // Porta serie para debug
    Serial.begin(9600);

    // Inicialização dos LEDs
    LedsInit();

    // Inicialização dos botões
    BtnsInit();

}

void loop() {	// Loop de Controlo

    BtnNumber = ReadButons();
    UpdateLeds(BtnNumber);

//    delay(5000); // pausa o programa durante 5 segundos
//    Cnt++;
//    Serial.println(Cnt);
//1.4 - O delay() é bloqueante, entao durante esses 5 segundos o microcontrolador não faz mais nada.
//  Os botões só são lidos uma vez em cada ciclo, por isso:
//  - é preciso ter o botão carregado no momento em que o loop() volta ao início para os LEDs mudarem;
//  - os LEDs ficam no mesmo estado durante 5 s, mesmo que solte o botão.


    // So envia quando ja passaram 5s desde o ultimo envio, sem bloquear o loop()
    if (millis() - PreviousMillis >= Interval) {
        PreviousMillis += Interval; // Guarda o instante deste envio para contar os próximos 5s a partir daqui
        Cnt++;
        Serial.println(Cnt);
    }

}
