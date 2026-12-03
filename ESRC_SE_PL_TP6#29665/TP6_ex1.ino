//////////////////////////////////////////////////////////////////////////////
// Ficha Prática 6 - ADC e PWM (LED RGB)
//////////////////////////////////////////////////////////////////////////////

#define RED	5  // RGB - RED
#define GRE 3  // RGB - GREEN
#define BLU 4  // RGB - BLUE
#define POT A0 // Potenciometro

unsigned long currentTimestamp = 0;
unsigned long prevTimestamp = 0;

// Device Drivers LED RGB
void RGB_Led_init(void){
    // Pinos 3,4 e 5 (PD3,PD4,PD5) configurados como OUTPUT
    DDRD |= (1 << GRE) | (1 << BLU) | (1 << RED)
}

void SET_RGB_COLOR(unsigned int color) { // Controo do Led RGB
    // ...
}


// ADC Device Drivers
void ADC_init(void){ 			 // Init ADC function

}

float ADC_read_Volt(void){ 		 // read sample from ADC function

}


void setup(){
    RGB_Led_init()
}

void loop(){

    // Number of milliseconds passed since the Arduino began running the current program
    currentTimestamp = millis();

    if (currentTimestamp - prevTimestamp > 100) { // 100 ms
        prevTimestamp = currentTimestamp;

        // ADC conversion
        // ...

        // Vin to color conversion
        // ...

        // Console log (Vin and color)
        // ...

        // LED update/refresh
        // ...

    }

}