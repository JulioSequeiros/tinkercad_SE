//////////////////////////////////////////////////////////////////////////////
// Ficha Prática 2 - Ex.2
//////////////////////////////////////////////////////////////////////////////

// Pinos ARDUINO
#define Led 13 // Pino do LED PB5
#define Btn 2  // Pino do botão PD2

// Nº de vezes que o botão foi pressionado
int cnt;

// Último estado lido do botão (para detetar a transição LOW -> HIGH)
int btnIntState = LOW;

void UpdateLed() { // Acende o LED se o contador for ímpar (ON) e apaga-o se for par (OFF)
    digitalWrite(Led, (cnt % 2 == 1) ? HIGH : LOW);
}

void setup() { 	// Função de Inicialização

    Serial.begin(9600);

    pinMode(Led, OUTPUT);
    pinMode(Btn, INPUT);

    UpdateLed();
    Serial.println(cnt);
}

void loop() {	// Loop de Controlo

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