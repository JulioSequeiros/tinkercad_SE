/////////////////////////////////////////////////
// Ficha Prática 1 - Revisões
/////////////////////////////////////////////////

int cnt = 0;	// define uma variável global do tipo inteira
String str;		// define um objecto do tipo string

int N;
int num[20];
int ind = 0;
bool swt = true;

/////////////////////////////////////////////////
// Função Setup - Inicialização
/////////////////////////////////////////////////
void setup() {
    Serial.begin(9600);
    Serial.println("In setup function");
    Serial.println("Quantos numeros? ");
}

/////////////////////////////////////////////////
// Função Loop - Loop de controlo
/////////////////////////////////////////////////
void loop() {
    if (Serial.available() > 0) {
        str = Serial.readString();		// Leitura de uma String da consola
        int valor = str.toInt();

        if (swt){
            //primeira entrada
            N = valor;
            ind = 0;
            swt = false;
            Serial.print("Introduza: ");
            Serial.print(N);
            Serial.println(" numeros, um de cada vez:");
        } else {
            //guarda numero
            num[ind] = valor;
            ind++;

            if (ind < N){
                Serial.print("Introduza o ");
                Serial.print(ind + 1);
                Serial.println(" numero: ");
            } else {
                //print normal
                Serial.println("Numeros normal:");
                for (int i = 0; i < N; i++) {
                    Serial.println(num[i]);
                }
                //print reverse
                Serial.println("Numeros inverso:");
                for (int i = N - 1; i >= 0; i--) {
                    Serial.println(num[i]);
                }

                //restart
                swt = true;
                Serial.println("Quantos numeros? ");
            }
        }
    }
}