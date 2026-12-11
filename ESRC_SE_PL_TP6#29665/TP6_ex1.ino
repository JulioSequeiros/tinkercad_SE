//////////////////////////////////////////////////////////////////////////////
// Ficha Prática 6 - ADC e PWM (LED RGB)
//////////////////////////////////////////////////////////////////////////////

#define RED	6  // RGB - RED
#define GRE 3  // RGB - GREEN
#define BLU 5  // RGB - BLUE
#define POT A0 // Potenciometro

unsigned long currentTimestamp = 0;
unsigned long prevTimestamp = 0;

// Device Drivers LED RGB
void RGB_Led_init(void){
    // Pinos 3,4 e 5 (PD3,PD4,PD5) configurados como OUTPUT
    DDRD |= (1 << GRE) | (1 << BLU) | (1 << RED);
}

void SET_RGB_COLOR(unsigned int color) { // Controo do Led RGB
    const unsigned char color_map[5][3] = {
        {255,   0,   0},  // 0 - vermelho
        {255, 127,   0},  // 1 - laranja
        {255, 255,   0},  // 2 - amarelo
        {  0, 255,   0},  // 3 - verde
        {  0,   0, 255}   // 4 - azul
    };

    analogWrite(RED, color_map[color][0]);
    analogWrite(GRE, color_map[color][1]);
    analogWrite(BLU, color_map[color][2]);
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

float ADC_read_Volt(void){ 		 // read sample from ADC function
    ADMUX &= ~((1 << MUX3) | (1 << MUX2) | (1 << MUX1) | (1 << MUX0)); // Seleciona o canal ADC0

    ADCSRA |= (1 << ADSC); // Start conversion
    while (ADCSRA & (1 << ADSC)); // Wait for end of conversion

    // Compute Digital Code (ler ADCL primeiro e depois ADCH)
    int digital_code = ADCL;
    digital_code |= (ADCH << 8);

    // Convert Digital Code to Volt
    float vin = digital_code * 5.0f / 1024;
    return vin;
}


void setup(){
    Serial.begin(9600);
    RGB_Led_init();
    ADC_init(); //Incializa a ADC
}

void loop(){

    // Number of milliseconds passed since the Arduino began running the current program
    currentTimestamp = millis();

    if (currentTimestamp - prevTimestamp >= 100) { // 100 ms
        prevTimestamp = currentTimestamp;

        // ADC conversion
        float vin = ADC_read_Volt();

        // Console log (Vin à décima de Volt)
        Serial.print("Vin = ");
        Serial.print(vin, 1);
        Serial.println(" V");

        // Vin to color conversion (Tabela 1)
        unsigned int color;
        if      (vin < 1) color = 0;
        else if (vin < 2) color = 1;
        else if (vin < 3) color = 2;
        else if (vin < 4) color = 3;
        else              color = 4;

        // LED update/refresh
        SET_RGB_COLOR(color);
    }
}