
long factorial(int n) {
    long resultado = 1;
    for (int i = 2; i <= n; i++){
        resultado *= i;
    }
    return resultado;
}

void setup(){
    Serial.begin(9600);
    Serial.println("Introduza um numero inteiro:");
}

void loop(){
    if (Serial.available() > 0) {
        int n = Serial.parseInt();

        if (n<0) {
            Serial.println("Factorial negativo.");
        } else {
            long resultado = factorial(n);
            Serial.print(n);
            Serial.print("! = ");
            Serial.println(resultado);
        }

        Serial.println("introduza outro numero:");
    }
}