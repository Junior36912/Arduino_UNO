#define BUZZER 8

// Função para tocar nota por duração
void playNote(int frequency, int duration) {
  if(frequency == 0) {
    delay(duration);
  } else {
    tone(BUZZER, frequency, duration);
    delay(duration * 1.3); // pequena pausa entre notas
    noTone(BUZZER);
  }
}

// Frequências das notas
int getFrequency(String note) {
  if(note == "C4") return 262;
  if(note == "D4") return 294;
  if(note == "E4") return 330;
  if(note == "F4") return 349;
  if(note == "G4") return 392;
  if(note == "A4") return 440;
  if(note == "B4") return 494;
  if(note == "C5") return 523;
  return 0; // pausa
}

// Música em formato Nota:Duração
String musicText = 
"C4:4 C4:4 G4:4 G4:4 A4:4 A4:4 G4:2 "
"F4:4 F4:4 E4:4 E4:4 D4:4 D4:4 C4:2 "
"G4:4 G4:4 F4:4 F4:4 E4:4 E4:4 D4:2 "
"G4:4 G4:4 F4:4 F4:4 E4:4 E4:4 D4:2 "
"C4:4 C4:4 G4:4 G4:4 A4:4 A4:4 G4:2 "
"F4:4 F4:4 E4:4 E4:4 D4:4 D4:4 C4:2";

void setup() {
  pinMode(BUZZER, OUTPUT);

  int start = 0;
  int end = 0;

  while(end < musicText.length()) {
    end = musicText.indexOf(' ', start);
    if(end == -1) end = musicText.length();

    String noteDuration = musicText.substring(start, end);
    int sep = noteDuration.indexOf(':');
    String note = noteDuration.substring(0, sep);
    int duration = noteDuration.substring(sep+1).toInt();

    int freq = getFrequency(note);
    int noteTime = 1000 / duration;

    playNote(freq, noteTime);

    start = end + 1;
  }
}

void loop() {
  // vazio, toca só uma vez
}
