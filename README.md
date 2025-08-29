# Esquema de Conexões para Projetos Arduino

## 1. Projeto: Brilha Estrelinha com Buzzer

**Componentes Necessários:**
- 1 Arduino Uno
- 1 Buzzer (ativo ou passivo)

**Conexões:**

| Arduino Pin | Componente |
|-------------|------------|
| 8           | Buzzer (+) |
| GND         | Buzzer (-) |

---

## 2. Projeto: Testar LEDs de Semáforo

**Componentes Necessários:**
- 1 Arduino Uno
- 3 LEDs (vermelho, amarelo, verde) ou um LED Semaforo (diferença é que o GND vai ser só 1 (um) e não precisa de resistor)
- 3 Resistores de 220Ω

**Conexões:**

| Arduino Pin | Componente     | Detalhes           |
|-------------|----------------|------------------|
| 2           | LED Vermelho (+)| com resistor 220Ω |
| 3           | LED Amarelo (+)| com resistor 220Ω |
| 4           | LED Verde (+)  | com resistor 220Ω |
| GND         | LEDs (-)       |                  |

---


## 3. Projeto: Genius Semáforo com Buzzer

**Componentes Necessários:**
- 1 Arduino Uno
- 3 LEDs (vermelho, amarelo, verde)
- 3 Botões push-button
- 1 Buzzer
- 3 Resistores de 220Ω (para LEDs)
- 3 Resistores de 10kΩ (para botões - pull-down)

**Conexões:**

| Arduino Pin | Componente     | Detalhes           |
|-------------|----------------|------------------|
| 3           | LED Verde (+)  | com resistor 220Ω |
| 4           | LED Amarelo (+)| com resistor 220Ω |
| 5           | LED Vermelho (+)| com resistor 220Ω|
| 6           | Botão Verde    | com resistor pull-down |
| 7           | Botão Amarelo  | com resistor pull-down |
| 8           | Botão Vermelho | com resistor pull-down |
| 9           | Buzzer (+)     |                  |
| GND         | LEDs (-)       |                  |
| GND         | Botões (lado comum)|               |
| GND         | Buzzer (-)     |                  |

---


## Notas Importantes

- Todos os projetos compartilham um **GND comum**.
- Os resistores são essenciais para proteger os LEDs.
- Para os botões no projeto Genius, use **configuração pull-down**:
  - Um lado do botão conectado ao pino do Arduino.
  - Outro lado conectado ao GND através de resistor de 10kΩ.
  - O mesmo pino do Arduino conectado a +5V através de resistor de 10kΩ (pull-down).
