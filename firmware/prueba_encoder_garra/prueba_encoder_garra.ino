// Diagnostico del encoder del JGA25-370 (fases A y B) conectado en J2.
// Pines segun CONEXIONES_VERSION_FINAL_2026-10-24.md: A = IO34, B = IO35
// (IO34/35 son solo entrada en el ESP32, sin pull-up interno; la placa ya
// trae R3/R4 de 10k a 3.3V, por eso aqui se usa INPUT normal, no INPUT_PULLUP).
//
// Uso: subir con la placa alimentada SOLO por USB (no hace falta 12V para
// esta prueba). Abrir Monitor Serie a 115200 baud y girar el eje del
// motorreductor a mano. Si A y B cambian entre 0 y 1 al girar, el encoder
// funciona. El orden exacto de A/B no importa para esta prueba (solo
// invierte el sentido de conteo, se ajusta despues en el firmware real).

const int PIN_A = 34;
const int PIN_B = 35;

int lastA = -1;
int lastB = -1;
long countA = 0;
long countB = 0;
unsigned long lastPrint = 0;

void setup() {
  Serial.begin(115200);
  pinMode(PIN_A, INPUT);
  pinMode(PIN_B, INPUT);
  delay(300);
  Serial.println();
  Serial.println("=== Diagnostico encoder JGA (fases A/B, J2) ===");
  Serial.println("Gira el eje del motorreductor a mano y observa los cambios.");
  Serial.println("Si A y B alternan entre 0 y 1, el encoder funciona.");
}

void loop() {
  int a = digitalRead(PIN_A);
  int b = digitalRead(PIN_B);

  if (a != lastA) {
    countA++;
    Serial.print("A cambio -> ");
    Serial.print(a);
    Serial.print("  (pulsos A: ");
    Serial.print(countA);
    Serial.println(")");
    lastA = a;
  }

  if (b != lastB) {
    countB++;
    Serial.print("B cambio -> ");
    Serial.print(b);
    Serial.print("  (pulsos B: ");
    Serial.print(countB);
    Serial.println(")");
    lastB = b;
  }

  if (millis() - lastPrint > 1000) {
    lastPrint = millis();
    Serial.print("Estado actual -> A=");
    Serial.print(a);
    Serial.print("  B=");
    Serial.println(b);
  }

  delay(2);
}
