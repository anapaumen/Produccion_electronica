// Prueba de giro - Motor Z (DRV8825 U1, conector P1)
// Pines: STEP=26, DIR=25, EN=33 (EN activo en bajo)
// VREF de U1 ajustado a ~0.257V (limite de corriente ~0.5A) antes de esta prueba.

const int PIN_STEP = 26;
const int PIN_DIR  = 25;
const int PIN_EN   = 33;

const int PASOS = 400;        // 400 pasos a 1/16 de micropaso = 1/8 de vuelta
const int RETARDO_US = 2000;  // 2 ms entre pasos = giro lento

void setup() {
  Serial.begin(115200);
  pinMode(PIN_STEP, OUTPUT);
  pinMode(PIN_DIR, OUTPUT);
  pinMode(PIN_EN, OUTPUT);

  digitalWrite(PIN_EN, HIGH);  // driver deshabilitado al inicio (seguridad)
  digitalWrite(PIN_STEP, LOW);
  digitalWrite(PIN_DIR, LOW);

  Serial.println("Listo. Escribe 'g' y Enter en el Monitor Serie para girar el motor.");
}

void loop() {
  if (Serial.available()) {
    char c = Serial.read();
    if (c == 'g') {
      Serial.println("Habilitando driver y girando...");
      digitalWrite(PIN_EN, LOW);
      delay(5);

      for (int i = 0; i < PASOS; i++) {
        digitalWrite(PIN_STEP, HIGH);
        delayMicroseconds(RETARDO_US);
        digitalWrite(PIN_STEP, LOW);
        delayMicroseconds(RETARDO_US);
      }

      digitalWrite(PIN_EN, HIGH);  // deshabilita de nuevo al terminar
      Serial.println("Listo, driver deshabilitado otra vez. Escribe 'g' para repetir.");
    }
  }
}
