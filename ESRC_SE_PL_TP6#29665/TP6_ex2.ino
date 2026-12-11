//////////////////////////////////////////////////////////////////////////////
// Ficha Prática 6 - ADC e PWM (LED RGB)
//////////////////////////////////////////////////////////////////////////////

#define RED	6  // RGB - RED
#define GRE 3  // RGB - GREEN
#define BLU 5  // RGB - BLUE
#define POT A0 // Potenciometro

volatile float vin = 0.0; // ultima tensao medida
volatile unsigned int cor = 0; // codigo de cor
volatile unsigned int periodo = 1000; // periodo do pisca em ms
volatile bool novaAmostra = false; // flag se tem uma amostra nov

unsigned long tLed() = 0; // instante da ultima troca ON/OFF
bool ledOn = false; // estado atual do LED

// Device Drivers LED RGB
void RGB_Led_init(void){
    // Pinos 3,4 e 5 (PD3,PD4,PD5) configurados como OUTPUT
    DDRD |= (1 << GRE) | (1 << BLU) | (1 << RED);
}

void LED_RGB(unsigned char r, unsigned char g, unsigned char b) {
    analogWrite(RED, r);
    analogWrite(GRE, g);
    analogWrite(BLU, b);
}

void SET_RGB_COLOR(unsigned int color) { // Controo do Led RGB
    const unsigned char color_map[5][3] = {
        {255,   0,   0},  // 0 - vermelho
        {255, 127,   0},  // 1 - laranja
        {255, 255,   0},  // 2 - amarelo
        {  0, 255,   0},  // 3 - verde
        {  0,   0, 255}   // 4 - azul
    };
    LED_RGB(color_map[color][0],
    color_map[color][1],
    color_map[color][2]);
}

// ADC Device Drivers
void ADC_init(void){ 			 // Init ADC function
    DDRC &= ~(1 << DDC0); // PC0 -> INPUT
    PORTC &= ~(1 << PORTC0); // desativa pull-up interno no PC0
    DIDR0 |= (1 << ADC0D); // desativa buffer digital no ADC0

    // AVCC e alinhamento a direita
    ADMUX = (1 << REFS0);

    // limpa flag ADIF e desativa interrupção ADIE e configura prescale a 128
    ADCSRA = (1 << ADIF) | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);

    // Ativa o ADC
    ADCSRA |= (1 << ADEN);
}

void Timer1_init(void){
    TCCR1A = 0; // OC1A/OC1B desligados
    TCCR1B = (1 << WGM12) | (1 << CS12); // Modo CTC (TOP = OCR1A), prescaler 256
    OCR1A = 6249; // 16MHz/256 = 62500Hz -> 0.1s = 6250 contagens
    TCNT1 = 0; // Reinicia o contador
    TIMSK1 = (1 << OCIE1A); // Ativa a interrupção Compare Match A
}

// TIMER1 INTERRUPT - a cada 100 ms
ISR(TIMER1_COMPA_vect) {
    ADCSRA |= (1 << ADSC); // Despoleta a conversão A/D
}

// ADC INTERRUPT
ISR(ADC_vect) { // new ADC value is ready
    // Lê ADCL primeiro e depois ADCH
    int digital_code = ADCL;
    digital_code |= (ADCH << 8);

    // Converte para Volt
    vin = digital_code * 5.0f / 1024;

    // Cor e período segundo a Tabela 2
    if      (vin < 1) { cor = 0; periodo = 1000; }
    else if (vin < 2) { cor = 1; periodo = 800;  }
    else if (vin < 3) { cor = 2; periodo = 600;  }
    else if (vin < 4) { cor = 3; periodo = 400;  }
    else              { cor = 4; periodo = 200;  }

    novaAmostra = true; // Avisa o loop que há amostra nova
}

void setup() {
    Serial.begin(9600);
    RGB_Led_init();
    ADC_init(); // Inicializa a ADC (com interrupção)
    Timer1_init(); // Inicializa o Timer_1 (100 ms)
    sei();
}

void loop(){
    // Copia as variáveis partilhadas com as interrupções desligadas,
    // para a ISR não as alterar a meio da leitura
    cli();
    bool          temAmostra = novaAmostra;
    float         v = vin;
    unsigned int  c = cor;
    unsigned int  p = periodo;
    novaAmostra = false;
    sei();

    // Console log (só quando há amostra nova)
    if (temAmostra) {
        Serial.print("Vin = ");
        Serial.print(v, 1);
        Serial.println(" V");
    }

    // LED em background: pisca com Ton = Toff = periodo / 2
    if (millis() - tLed >= p / 2) {
        tLed = millis();
        ledOn = !ledOn;

        if (ledOn) SET_RGB_COLOR(c);   // aceso na cor da Tabela 2
        else       LED_RGB(0, 0, 0);   // apagado
    }
}