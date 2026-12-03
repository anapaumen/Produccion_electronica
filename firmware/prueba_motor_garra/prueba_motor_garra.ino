// Prueba del motorreductor de la garra (JGA25-370 + TB6612/ROB-14450, U3/J2).
// Pines segun CONEXIONES_VERSION_FINAL_2026-10-24.md:
//   G_AIN1 = IO15, G_AIN2 = IO2, G_PWM = IO4
// STBY de U3 esta fijo en alto por hardware (no se controla desde aqui).
//
// Seguridad: PWM limitado a 60% y tiempo maximo por movimiento (se detiene
// solo aunque no llegue el comando de stop). Probar con la fuente en bajo
// amperaje, un solo actuador a la vez, como se hizo con los motores Z y Y.
//
// Comandos por Monitor Serie (115200 baud):
//   a = abrir
//   c = cerrar
//   s = detener

const int AIN1 = 15;
const int AIN2 = 2;
const int PIN_PWM = 4;

const int PWM_DUTY = 153;              // 60% de 255
const unsigned long MAX_RUN_MS = 1500; // tiempo maximo por movimiento

unsigned long moveStart = 0;
bool moving = false;

void detener() {
  digitalWrite(AIN1, LOW);
  digitalWrite(AIN2, LOW);
  ledcWrite(PIN_PWM, 0);
  moving = false;
  Serial.println("Detenido.");
}

void mover(bool abrir) {
  digitalWrite(AIN1, abrir ? HIGH : LOW);
  digitalWrite(AIN2, abrir ? LOW : HIGH);
  ledcWrite(PIN_PWM, PWM_DUTY);
  moveStart = millis();
  moving = true;
  Serial.println(abrir ? "Abriendo..." : "Cerrando...");
}

void setup() {
  Serial.begin(115200);
  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);
  digitalWrite(AIN1, LOW);
  digitalWrite(AIN2, LOW);
  ledcAttach(PIN_PWM, 5000, 8);
  ledcWrite(PIN_PWM, 0);
  delay(300);
  Serial.println();
  Serial.println("=== Prueba motorreductor garra (U3/J2) ===");
  Serial.println("Comandos: a=abrir  c=cerrar  s=detener");
  Serial.print("PWM limitado a ");
  Serial.print((PWM_DUTY * 100) / 255);
  Serial.println("%, tiempo maximo por movimiento 1.5 s.");
}

void loop() {
  if (Serial.available()) {
    char cmd = Serial.read();
    if (cmd == 'a') mover(true);
    else if (cmd == 'c') mover(false);
    else if (cmd == 's') detener();
  }

  if (moving && millis() - moveStart > MAX_RUN_MS) {
    Serial.println("Tiempo maximo alcanzado.");
    detener();
  }
}
