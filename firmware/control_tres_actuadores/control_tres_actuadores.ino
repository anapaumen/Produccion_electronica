// Control manual de los 3 actuadores del robot por teclado (Monitor Serie, 115200 baud).
// Junta la logica ya probada por separado en:
//   prueba_motor_z_p1.ino (Z, DRV8825 U1/P1)
//   prueba_motor_y_p2.ino (Y, DRV8825 U2/P2)
//   prueba_motor_garra.ino (garra, TB6612FNG U3/J2)
// Sin cambios de pines ni de logica de seguridad respecto a esas pruebas.
//
// IMPORTANTE: mueve un actuador a la vez y espera a que termine antes de
// mandar otro comando. Los pasos de Z/Y son bloqueantes (~1.6 s cada uno);
// si mandas un comando de motor mientras la garra sigue abriendo/cerrando,
// el tope de 1.5 s de la garra se puede retrasar hasta que el stepper
// termine. No es peligroso si no haces esto, pero evitalo.
//
// Comandos:
//   1 = Z adelante     2 = Z atras
//   3 = Y adelante      4 = Y atras
//   5 = Garra abrir     6 = Garra cerrar     0 = Garra detener

// --- Motor Z (DRV8825 U1) ---
const int Z_STEP = 26;
const int Z_DIR  = 25;
const int Z_EN   = 33;   // activo en bajo

// --- Motor Y (DRV8825 U2, sin EN: siempre habilitado) ---
const int Y_STEP = 32;
const int Y_DIR  = 27;

const int PASOS = 400;        // 1/8 de vuelta a 1/16 de micropaso
const int RETARDO_US = 2000;  // 2 ms entre pasos, giro lento

// --- Garra (TB6612FNG U3) ---
const int G_AIN1 = 15;
const int G_AIN2 = 2;
const int G_PWM  = 4;
const int G_PWM_DUTY = 153;              // 60% de 255
const unsigned long G_MAX_RUN_MS = 1500; // tiempo maximo por movimiento

unsigned long garraInicio = 0;
bool garraMoviendo = false;

void moverStepper(int pinStep, int pinDir, bool adelante) {
  digitalWrite(pinDir, adelante ? LOW : HIGH);
  for (int i = 0; i < PASOS; i++) {
    digitalWrite(pinStep, HIGH);
    delayMicroseconds(RETARDO_US);
    digitalWrite(pinStep, LOW);
    delayMicroseconds(RETARDO_US);
  }
}

void moverZ(bool adelante) {
  Serial.println(adelante ? "Z adelante..." : "Z atras...");
  digitalWrite(Z_EN, LOW);   // habilita el driver
  delay(5);
  moverStepper(Z_STEP, Z_DIR, adelante);
  digitalWrite(Z_EN, HIGH);  // deshabilita de nuevo
  Serial.println("Z listo.");
}

void moverY(bool adelante) {
  Serial.println(adelante ? "Y adelante..." : "Y atras...");
  moverStepper(Y_STEP, Y_DIR, adelante);
  Serial.println("Y listo.");
}

void garraDetener() {
  digitalWrite(G_AIN1, LOW);
  digitalWrite(G_AIN2, LOW);
  ledcWrite(G_PWM, 0);
  garraMoviendo = false;
  Serial.println("Garra detenida.");
}

void garraMover(bool abrir) {
  digitalWrite(G_AIN1, abrir ? HIGH : LOW);
  digitalWrite(G_AIN2, abrir ? LOW : HIGH);
  ledcWrite(G_PWM, G_PWM_DUTY);
  garraInicio = millis();
  garraMoviendo = true;
  Serial.println(abrir ? "Garra abriendo..." : "Garra cerrando...");
}

void setup() {
  Serial.begin(115200);

  pinMode(Z_STEP, OUTPUT);
  pinMode(Z_DIR, OUTPUT);
  pinMode(Z_EN, OUTPUT);
  digitalWrite(Z_EN, HIGH);  // Z deshabilitado al inicio (seguridad)
  digitalWrite(Z_STEP, LOW);
  digitalWrite(Z_DIR, LOW);

  pinMode(Y_STEP, OUTPUT);
  pinMode(Y_DIR, OUTPUT);
  digitalWrite(Y_STEP, LOW);
  digitalWrite(Y_DIR, LOW);

  pinMode(G_AIN1, OUTPUT);
  pinMode(G_AIN2, OUTPUT);
  digitalWrite(G_AIN1, LOW);
  digitalWrite(G_AIN2, LOW);
  ledcAttach(G_PWM, 5000, 8);
  ledcWrite(G_PWM, 0);

  delay(300);
  Serial.println();
  Serial.println("=== Control de los 3 actuadores ===");
  Serial.println("1=Z adelante  2=Z atras");
  Serial.println("3=Y adelante  4=Y atras");
  Serial.println("5=Garra abrir  6=Garra cerrar  0=Garra detener");
  Serial.println("Mueve un actuador a la vez y espera a que termine.");
}

void loop() {
  if (Serial.available()) {
    char c = Serial.read();
    switch (c) {
      case '1': moverZ(true); break;
      case '2': moverZ(false); break;
      case '3': moverY(true); break;
      case '4': moverY(false); break;
      case '5': garraMover(true); break;
      case '6': garraMover(false); break;
      case '0': garraDetener(); break;
    }
  }

  if (garraMoviendo && millis() - garraInicio > G_MAX_RUN_MS) {
    Serial.println("Garra: tiempo maximo alcanzado.");
    garraDetener();
  }
}
