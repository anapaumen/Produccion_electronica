// Prueba de giro - Motor Y (DRV8825 U2, conector P2)
// Pines: STEP=32, DIR=27 (EN de U2 no esta conectado a la ESP32: el driver
// siempre esta habilitado por diseno, por eso este sketch no controla EN).
// VREF de U2 ajustado a ~0.24V (limite de corriente ~0.48A) antes de esta prueba.

const int PIN_STEP = 32;
const int PIN_DIR  = 27;

const int PASOS = 400;        // 400 pasos a 1/16 de micropaso = 1/8 de vuelta
const int RETARDO_US = 2000;  // 2 ms entre pasos = giro lento

void setup() {
  Serial.begin(115200);
  pinMode(PIN_STEP, OUTPUT);
  pinMode(PIN_DIR, OUTPUT);

  digitalWrite(PIN_STEP, LOW);
  digitalWrite(PIN_DIR, LOW);

  Serial.println("Listo. Escribe 'g' y Enter en el Monitor Serie para girar el motor.");
}

void loop() {
  if (Serial.available()) {
    char c = Serial.read();
    if (c == 'g') {
      Serial.println("Girando...");

      for (int i = 0; i < PASOS; i++) {
        digitalWrite(PIN_STEP, HIGH);
        delayMicroseconds(RETARDO_US);
        digitalWrite(PIN_STEP, LOW);
        delayMicroseconds(RETARDO_US);
      }

      Serial.println("Listo. Escribe 'g' para repetir.");
    }
  }
}
