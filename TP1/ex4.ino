/////////////////////////////////////////////////
// Ficha Prática 1 - Revisões
/////////////////////////////////////////////////

int cnt = 0;	// define uma variável global do tipo inteira
String str;		// define um objecto do tipo string

float arr[]={3.0,5.2,7.4,2.5,3.6,8.2,1.1,7.8,4.5,2.2,7.0};

int N = sizeof(arr) / sizeof(arr[0]);

/////////////////////////////////////////////////
// Função Setup - Inicialização
/////////////////////////////////////////////////
void setup() {
    Serial.begin(9600);
    Serial.println("In setup function");

    float max = arr[0];
    float min = arr[0];
    float add = 0;

    //search
    for (int i = 0; i < N; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }

        if (arr[i] < min) {
            min = arr[i];
        }

        add = add + arr[i];
    }

    float media = add / N;

    Serial.print("Quantidade:");
    Serial.println(N);

    Serial.print("Maior:");
    Serial.println(max);

    Serial.print("Menor:");
    Serial.println(min);

    Serial.print("media:");
    Serial.println(media);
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