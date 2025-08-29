// Definição dos pinos
const int RED_LED = 5;
const int YELLOW_LED = 4;
const int GREEN_LED = 3;

const int RED_BUTTON = 8;
const int YELLOW_BUTTON = 7;
const int GREEN_BUTTON = 6;

const int BUZZER = 9;

// Arrays para gerenciamento eficiente dos pinos
const int leds[] = {GREEN_LED, YELLOW_LED, RED_LED};
const int buttons[] = {GREEN_BUTTON, YELLOW_BUTTON, RED_BUTTON};

// Frequências para cada cor e eventos
const int GREEN_FREQ = 400;
const int YELLOW_FREQ = 600;
const int RED_FREQ = 800;
const int SUCCESS_FREQ = 1000;
const int ERROR_FREQ = 200;
const int START_FREQ = 1200;

// Variáveis do jogo
int sequence[100]; // Armazena a sequência (até 100 elementos)
int level = 1;     // Nível atual (tamanho da sequência)
int gameSpeed = 500; // Velocidade inicial do jogo (ms)

// Variáveis de estado
unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 50;
int lastButtonState[3] = {HIGH, HIGH, HIGH};
int currentButtonState[3] = {HIGH, HIGH, HIGH};

void setup() {
  Serial.begin(9600);
  
  // Configura pinos como entrada/saída
  for(int i = 0; i < 3; i++) {
    pinMode(leds[i], OUTPUT);
    pinMode(buttons[i], INPUT_PULLUP);
    digitalWrite(leds[i], LOW);  // Garante que todos começam apagados
  }
  
  pinMode(BUZZER, OUTPUT);
  
  randomSeed(analogRead(0));  // Melhora a aleatoriedade
  
  // Inicia o jogo
  startGame();
}

void loop() {
  // Gera uma nova sequência se for o primeiro nível
  if (level == 1) {
    generateSequence();
  }
  
  // Mostra a sequência atual para o jogador
  playSequence();
  
  // Aguarda a resposta do jogador
  bool success = getPlayerInput();
  
  // Verifica se o jogador acertou
  if (success) {
    levelUp();
  } else {
    gameOver();
  }
  
  delay(1000);  // Espera entre rodadas
}

void startGame() {
  // Toca som de início
  tone(BUZZER, START_FREQ, 300);
  delay(500);
  
  // Pisca todos os LEDs
  for (int i = 0; i < 3; i++) {
    digitalWrite(leds[i], HIGH);
  }
  delay(300);
  for (int i = 0; i < 3; i++) {
    digitalWrite(leds[i], LOW);
  }
  Serial.println("=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=");
  Serial.println("Jogo Genius Iniciado!");
  Serial.println("Memorize a sequência e repita-a.");
  Serial.println("Nível: " + String(level));
}

void generateSequence() {
  for (int i = 0; i < 100; i++) {
    sequence[i] = random(0, 3); // Gera números entre 0 e 2
  }
}

void playSequence() {
  Serial.println("Observe a sequência...");
  
  for (int i = 0; i < level; i++) {
    int ledIndex = sequence[i];
    digitalWrite(leds[ledIndex], HIGH);
    playTone(ledIndex);
    delay(gameSpeed);
    digitalWrite(leds[ledIndex], LOW);
    delay(200);
  }
}

bool getPlayerInput() {
  Serial.println("=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=");
  Serial.println("Sua vez! Repita a sequência.");
  
  for (int i = 0; i < level; i++) {
    unsigned long startTime = millis();
    bool buttonPressed = false;
    int playerInput = -1;
    
    // Aguarda o jogador pressionar um botão (com timeout de 5 segundos)
    while (!buttonPressed && (millis() - startTime < 5000)) {
      for (int j = 0; j < 3; j++) {
        int reading = digitalRead(buttons[j]);
        
        if (reading != lastButtonState[j]) {
          lastDebounceTime = millis();
        }
        
        if ((millis() - lastDebounceTime) > debounceDelay) {
          if (reading != currentButtonState[j]) {
            currentButtonState[j] = reading;
            
            if (currentButtonState[j] == LOW) {
              buttonPressed = true;
              playerInput = j;
              digitalWrite(leds[j], HIGH);
              playTone(j);
              delay(300);
              digitalWrite(leds[j], LOW);
              break;
            }
          }
        }
        lastButtonState[j] = reading;
      }
    }
    
    // Timeout - jogador não respondeu a tempo
    if (!buttonPressed) {
      Serial.println("Tempo esgotado!");
      return false;
    }
    
    // Verifica se o jogador acertou
    if (playerInput != sequence[i]) {
      Serial.println("Errou! Esperado: " + String(sequence[i]) + ", Pressionado: " + String(playerInput));
      return false;
    }
  }
  
  return true;
}

void playTone(int index) {
  int frequency = 0;
  
  switch(index) {
    case 0: frequency = GREEN_FREQ; break;
    case 1: frequency = YELLOW_FREQ; break;
    case 2: frequency = RED_FREQ; break;
  }
  
  tone(BUZZER, frequency, 300);
}

void levelUp() {
  level++;
  gameSpeed = max(200, gameSpeed - 20); // Aumenta a velocidade, com mínimo de 200ms
  
  Serial.println("Acertou! Próximo nível: " + String(level));
  tone(BUZZER, SUCCESS_FREQ, 500);
  
  // Feedback visual de acerto
  for (int i = 0; i < 3; i++) {
    digitalWrite(leds[i], HIGH);
  }
  delay(300);
  for (int i = 0; i < 3; i++) {
    digitalWrite(leds[i], LOW);
  }
}

void gameOver() {
  Serial.println("=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=");
  Serial.println("Game Over! Pontuação final: " + String(level - 1));
  Serial.println("=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=");
  tone(BUZZER, ERROR_FREQ, 1000);
  
  // Pisca os LEDs rapidamente para indicar fim de jogo
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 3; j++) {
      digitalWrite(leds[j], HIGH);
    }
    delay(200);
    for (int j = 0; j < 3; j++) {
      digitalWrite(leds[j], LOW);
    }
    delay(200);
  }
  
  // Reinicia o jogo
  level = 1;
  gameSpeed = 500;
  delay(2000);
  startGame();
}