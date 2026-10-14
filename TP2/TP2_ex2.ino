//////////////////////////////////////////////////////////////////////////////
// Ficha Prática 2 - Ex.2
//////////////////////////////////////////////////////////////////////////////

// Pinos ARDUINO
#define Led 13 // Pino do LED PB5 -> bit 5 dos registos DDRB / PORTB
#define Btn 2  // Pino do botão PD2 -> bit 2 dos registos DDRD / PORTD / PIND

// Nº de vezes que o botão foi pressionado
int cnt;

// Último estado lido do botão (para detetar a transição LOW -> HIGH)
int btnIntState = LOW;

void UpdateLed() { // Acende o LED se o contador for ímpar (ON) e apaga-o se for par (OFF)
    digitalWrite(Led, (cnt % 2 == 1) ? HIGH : LOW);

    // Se o digitalWrite do Led for HIGH coloca a 1 o bit 5 do registo PORTB
    // Se o digitalWrite do Led for LOW coloca a 0 o bit 5 do registo PORTB
}

void setup() { 	// Função de Inicialização

    Serial.begin(9600);

    pinMode(Led, OUTPUT); //coloca a 1 o bit 5 do registo DDRB entao PB5 esta como OUTPUT
    pinMode(Btn, INPUT); //coloca a 0 o bit 2 do registo DDRD entao o PD2 esta como INPUT,
    //tambem coloca 0 o bit 2 do registo PORTD para ter o pull-up interno desligado

    UpdateLed();
    Serial.println(cnt);
}

void loop() {	// Loop de Controlo

    // Polling: digitalRead(Btn) lê o bit 2 do registo PIND
    // 1 -> HIGH (botão pressionado), 0 -> LOW (botão solto)
    int btnState = digitalRead(Btn);

    // Conta apenas no momento em que o botão é pressionado (LOW -> HIGH),
    // assim manter o botão carregado não incrementa várias vezes
    if (btnState == HIGH && btnIntState == LOW){
        cnt++;
        Serial.println(cnt);
        UpdateLed(); // ímpar = ON, par = OFF
    }

    // Guarda o estado atual para comparar na próxima passagem do loop()
    btnIntState = btnState;

}