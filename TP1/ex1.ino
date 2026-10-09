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
    Serial.println("Introduza um numero inteiro:");
}

/////////////////////////////////////////////////
// Função Loop - Loop de controlo
/////////////////////////////////////////////////
void loop() {
    if (Serial.available() > 0) {
        str = Serial.readString();		// Leitura de uma String da consola
        int num = str.toInt();

        Serial.print("Numero Introduzido: ");
        Serial.println(num);

        if (num > 0) {
            Serial.println("O numero e positivo.");
        } else if (num < 0) {
            Serial.println("O numero e negativo.");
        } else {
            Serial.println("O numero e zero.");
        }

        Serial.println("Introduza um numero inteiro:");
    }
}