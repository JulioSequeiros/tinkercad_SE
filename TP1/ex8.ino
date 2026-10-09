long fibonacci(int n){
    if (n <= 1){
        return n;
    }
    return fibonacci(n-1) + fibonacci(n-2);

}

void setup(){
    Serial.begin(9600);
    Serial.println("Introduza um numero inteiro:");
}

void loop(){
    if (Serial.available() > 0){
        int n = Serial.parseInt();

        if (n < 0) {
            Serial.println("Fibonacci negativo.");
        } else {
            Serial.print("fibonacci(");
            Serial.print(n);
            Serial.print(") = ");
            Serial.println(fibonacci(n));
        }

        Serial.println("introduza outro numero:");
    }
}