// Sensor IR conectado no pino A0
int sensorPin = A0;
int valorSensor = 0;

void setup() {
  Serial.begin(9600); // inicializa a comunicação serial
}

void loop() {
  int valor = analogRead(A0);
  float distancia = map(valor, 200, 800, 30, 5); // exemplo: valores de teste convertidos para cm

  Serial.println(distancia);         // imprime no Serial Monitor
  delay(200);                          // espera 200ms
}
