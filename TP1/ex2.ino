/////////////////////////////////////////////////
// Ficha Prática 1 - Revisões
/////////////////////////////////////////////////

int cnt = 0;	// define uma variável global do tipo inteira
String str;		// define um objecto do tipo string

/////////////////////////////////////////////////
// Função Setup - Inicialização
/////////////////////////////////////////////////
void setup() {
    Serial.begin(9600);
    Serial.println("In setup function");
    Serial.println("Introduza um numero entre 1 e 10:");
}

/////////////////////////////////////////////////
// Função Loop - Loop de controlo
/////////////////////////////////////////////////
void loop() {
    if (Serial.available() > 0) {
        str = Serial.readString();		// Leitura de uma String da consola
        int num = str.toInt();

        if (num >= 1 && num <= 10) {
            Serial.print("Tabuada do ");
            Serial.println(num);

            for (int i = 1; i <= 10; i++){
                Serial.print(num);
                Serial.print(" x ");
                Serial.print(i);
                Serial.print(" = ");
                Serial.println(num * i);
            }
        } else {
            Serial.println("Numero invalido. Introduza um numero entre 1 e 10.");
        }
        Serial.println("Introduza um numero entre 1 e 10:");
    }
}