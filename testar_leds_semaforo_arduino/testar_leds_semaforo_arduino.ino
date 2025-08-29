// Definindo os pinos dos LEDs
#define RED_LED 2
#define YELLOW_LED 3
#define GREEN_LED 4

void setup() {
  // Configura os pinos como saída
  pinMode(RED_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
}

void loop() {
  // Acende o vermelho
  digitalWrite(RED_LED, HIGH);
  delay(1000); // 1 segundo
  digitalWrite(RED_LED, LOW);

  // Acende o amarelo
  digitalWrite(YELLOW_LED, HIGH);
  delay(1000);
  digitalWrite(YELLOW_LED, LOW);

  // Acende o verde
  digitalWrite(GREEN_LED, HIGH);
  delay(1000);
  digitalWrite(GREEN_LED, LOW);
}
