#define BTN 2
#define PIN_R 6 // ~ PWM PIN IN ARDUINO
#define PIN_G 3 // ~ PWM PIN IN ARDUINO
#define PIN_B 5 // ~ PWM PIN IN ARDUINO

#define BTN_FLANCO RISING // Flanco do sinal do botao que gera o evento

// TEMPOS

#define T_FADE      4000UL //duração do fade do vermelho
#define T_VERDE     1000UL // tempo a verde
#define T_MEIO_PER  250UL // metade do periodo de 500ms
#define T_DEBOUNCE  200UL // ignora ressaltos do butao durante 200ms
#define N_PISCAS    3 // numero de piscas a mostrar o resultado

// ESTADOS
enum Estado { FADE_VERMELHO, VERDE, PISCA_AZUL, PISCA_RESULTADO};
void entrarEstado(Estado novo); // prototipo: tem de vir depois do enum

Estado  estado;  //estado atual da maquina
unsigned long tInicio; // instante em que se entrou no estado
unsigned long tCount; // instante da ultima comutacao ON/OFF do led
bool ledOn; // true se o led esta aceso
unsigned int contaAzul; // numero de vezes que o led esteve azul
unsigned char corResultado; // codigo de cor (0..6) a seguir a tabela
unsigned char piscas; // numero de piscas ja feitas no estado PISCA_RESULTADO

volatile bool evBotao= false; // flag do evento do botão
volatile unsigned long tUltimoBotao = 0; // ultimo toque aceite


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
void ISR_Botao(){
    unsigned long agora = millis();
    if (agora - tUltimoBotao > T_DEBOUNCE) { // debounce para ignorar os ressaltos mecanicos
        evBotao = true; // gera o evento BOTAO
        tUltimoBotao = agora;
    }
}

void entrarEstado(Estado novo){
    estado = novo;
    tInicio = millis(); // Comeca a contar o tempo do novo estado

    switch (novo){
        case FADE_VERMELHO:
        RGB_Led(255,0,0);
        break;
        case VERDE:
        RGB_Led(0,255,0);
        break;
        case PISCA_AZUL:
        evBotao = false;
        contaAzul = 1;

        ledOn = true;
        tCount = tInicio;
        RGB_Led(0,0,255);
        break;
        case PISCA_RESULTADO: {
            unsigned int c = contaAzul / 5;
            corResultado = (c > 6) ? 6 : c;
            piscas = 0;
            ledOn = true;
            tCount = tInicio;
            SET_RGB_COLOR(corResultado);
            break;
        }
    }
}

// S1: vermelho a apagar-se de forma linear ao longo de 4 s
void estadoFadeVermelho(){
    unsigned long t = millis() - tInicio;        // tempo dentro deste estado

    if (t >= T_FADE){
        entrarEstado(VERDE);                     // passaram 4 s
    } else {
        // t = 0 -> 255 (máximo) ... t = 4000 -> 0 (apagado)
        unsigned char brilho = 255 - (255UL * t) / T_FADE;
        RGB_Led(brilho, 0, 0);
    }
}

// S2: verde fixo durante 1 s
void estadoVerde(){
    if (millis() - tInicio >= T_VERDE){
        entrarEstado(PISCA_AZUL);                // passou 1 s
    }
}

// S3: azul a piscar e a contar as vezes que acende, até carregar no botão
void estadoPiscaAzul(){
    if (evBotao){                                // BOTÃO
        evBotao = false;                         // "consome" o evento
        Serial.print("O LED acendeu a azul ");
        Serial.print(contaAzul);
        Serial.println(" vezes");
        entrarEstado(PISCA_RESULTADO);
    }
    else if (millis() - tCount >= T_MEIO_PER){   // passaram 250 ms
        tCount += T_MEIO_PER;                    // mantém o ritmo certo, sem acumular atrasos
        ledOn = !ledOn;                          // ON <-> OFF

        if (ledOn){
            RGB_Led(0, 0, 255);
            contaAzul++;                         // mais uma vez que acendeu a azul
        } else {
            RGB_Led(0, 0, 0);
        }
    }
}

// S4: pisca 3 vezes na cor que representa contaAzul e recomeça tudo
void estadoPiscaResultado(){
    if (millis() - tCount >= T_MEIO_PER){        // passaram 250 ms
        tCount += T_MEIO_PER;

        if (ledOn){                              // estava aceso -> apaga
            RGB_Led(0, 0, 0);
            ledOn = false;
            piscas++;                            // se piscou soma
        }
        else if (piscas >= N_PISCAS){            // já piscou 3 vezes
            entrarEstado(FADE_VERMELHO);         // repete todo o processo
        }
        else {                                   // estava apagado -> acende
            SET_RGB_COLOR(corResultado);
            ledOn = true;
        }
    }
}

void setup(){
    Serial.begin(9600);

    pinMode(PIN_R, OUTPUT);
    pinMode(PIN_G, OUTPUT);
    pinMode(PIN_B, OUTPUT);
    pinMode(BTN, INPUT);

    // Associa a ISR ao pino 2
    attachInterrupt(digitalPinToInterrupt(BTN), ISR_Botao, BTN_FLANCO);

    entrarEstado(FADE_VERMELHO);   // estado inicial
}

void loop(){
    switch (estado){
        case FADE_VERMELHO:   estadoFadeVermelho();   break;
        case VERDE:           estadoVerde();          break;
        case PISCA_AZUL:      estadoPiscaAzul();      break;
        case PISCA_RESULTADO: estadoPiscaResultado(); break;
    }
}