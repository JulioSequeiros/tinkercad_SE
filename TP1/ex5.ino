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

    float soma = 0;

    for (int k = 1 ; k <= 150; k++) {
        float num = 2 * k - 1;
        float dem = k;

        soma = soma + (num/dem);
    }
    Serial.print("O resultado da soma = ");
    Serial.println(soma);
}

/////////////////////////////////////////////////
// Função Loop - Loop de controlo
/////////////////////////////////////////////////
void loop() {
    if (Serial.available() > 0) {
        str = Serial.readString();        // Leitura de uma String da consola
        int valor = str.toInt();
    }
}