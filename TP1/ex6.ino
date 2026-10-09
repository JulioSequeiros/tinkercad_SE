/////////////////////////////////////////////////
// Ficha Prática 1 - Revisões
/////////////////////////////////////////////////

int cnt = 0; // define uma variável global do tipo inteira
String str; // define um objecto do tipo string

char testaPrimo(int x);

/////////////////////////////////////////////////
// Função Setup - Inicialização
/////////////////////////////////////////////////

void setup(){
    Serial.begin(9600);
    Serial.println("Introduza um numero inteiro:");
}

/////////////////////////////////////////////////
// Função Loop - Loop de controlo
/////////////////////////////////////////////////

void loop() {
    if (Serial.available() > 0) {
        str = Serial.readString(); // Leitura de uma String da consola
        int x = str.toInt();

        if (testaPrimo(x) == 0) {
            Serial.print(x);
            Serial.println(" e um numero primo.");
        } else {
            Serial.print(x);
            Serial.println(" nao e um numero primo.");
        }
    }
}

char testaPrimo(int x) {
    if (x < 2) {
        return 1;
    }
    for (int i = 2; i <= x / 2; i++ ){
        if(x % i == 0){
            return 1;
        }
    }
    return 0;
}