//////////////////////////////////////////////////////////////////////////////
//
// Ficha Prática 5 - PWM (LED RGB)
//
// A - Protótipos das funções Arduino C a utilizar para efectuar Digital I/O:
//   void pinMode(int pin_ID, bool INPUT/OUTPUT) - define a direcção do fluxo INPUT/OUTPUT
//   void digitalWrite(int pin_ID, bool LOW/HIGH)- escreve na porta digital pin_ID o valor LOW/HIGH
//   int digitalRead(int pin_ID) - lê o valor lógico (LOW/HIGH) da porta digital pin_ID
//   int digitalWrite(int pin_ID, unsigned char dc) - gera um pulso PWM com dutyCycle dc no pino pin_ID
//
// B - Datasheet do ATMEGA328
//  http://ww1.microchip.com/downloads/en/devicedoc/atmel-42735-8-bit-avr-microcontroller-atmega328-328p_datasheet.pdf
//
//////////////////////////////////////////////////////////////////////////////

#define BTN 2
#define PIN_R 6 // ~ PWM PIN IN ARDUINO
#define PIN_G 3 // ~ PWM PIN IN ARDUINO
#define PIN_B 5 // ~ PWM PIN IN ARDUINO

#define BTN_FLANCO RISING // Flanco do sinal do botao que gera o evento

// TEMPOS

#define T_FADE      4000UL
#define T_VERDE     1000UL
#define T_MEIO_PER  250UL
#define T_DEBOUNCE  200UL
#define N_PISCAS    3


enum Estado { FADE_VERMELHO, VERDE, PISCA_AZUL, PISCA_RESULTADO};

// Acende o LED RGB com uma intensidade (0 a 255) para cada canal
void RGB_Led(unsigned char r,unsigned char g,unsigned char b){
    analogWrite(6,r); //PWM VERMELHO
    analogWrite(3,g); //PWM GREEN
    analogWrite(5,b); //PWM AZUL
}

// Recebe um indice de cor (0 e 6) e envia ao LED os valores RGB dessa cor
void SET_RGB_COLOR(unsigned int color){
    const unsigned char color_map[7][3] = {
        {255,   0,   0}, // [0] - RED
        {255, 127,   0}, // [1] - ORANGE
        {255, 255,   0}, // [2] - YELLOW
        {  0, 255,   0}, // [3] - GREEN
        {  0,   0, 255}, // [4] - BLUE
        { 75,   0, 130}, // [5] - INDIGO
        {143,   0, 255}  // [6] - VIOLET
    };

    // Le as tres componentes da linha componentes da linha escolhida e passa-as ao LED
    RGB_Led(color_map[color][0],   // R
    color_map[color][1],   // G
    color_map[color][2]);  // B
}

// Inicia automaticamente quando ha um flanco no pino 2
void ISR(){
    unsigned long agora = millis();
    if (agora - tUltimoBotao > T_DEBOUNCE) { // debounce para ignorar os ressaltos mecanicos
        enBotao = true; // gera o evento BOTAO
        tUltimoBotao = agora;
    }
}

// ESTADOS
// Incia o estado em novo e executa as açoes de INPUT do estado
void entrarEstados(Estado novo){
    estado = novo;
    tInicio = millis(); // Comeca a contar o tempo do novo estado
}

void setup(){
    Serial.begin(9600);

    Serial.println("===== Escolha a cor do LED RGB =====");
    Serial.print("Introduza um numero (0-6): ");

    // Coloca 1 nos pinos 3,5,6 como OUTPUT, os outros pinos coloca a 0 como INPUT
    DDRD = B1101000;
}

void loop(){
    if (Serial.available() > 0){
        char c = Serial.read();

        // So aceita os digitos 0 a 6
        if (c >= '0' && c <= '6'){
            SET_RGB_COLOR(c - '0');
        }
        Serial.println(c);
    }
}