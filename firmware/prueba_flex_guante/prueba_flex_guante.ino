// Prueba del sensor flex del guante (J3). No hace falta tener puesto el
// capacitor C2 (100 nF, aun pendiente de compra): solo filtra ruido, no es
// necesario para esta prueba.
// Conexion segun docs/NOTAS_FIRMWARE_GUANTE.md / CONTEXTO_GUANTE.md:
//   J3: 1=3.3V -> sensor flex -> nodo FLEX (pin 2, leido en IO34) -> R1 (47k) -> GND
// IO34 es solo entrada en el ESP32 (sin pull-up interno, no aplica aqui) y
// tiene ADC (ADC1, 12 bits, 0-4095 ~ 0-3.3V).
//
// Uso: subir con el guante alimentado solo por USB. Abrir Monitor Serie a
// 115200 baud y doblar el sensor flex con la mano.
// El valor debe BAJAR al doblarlo (la resistencia del flex sube, lo que baja
// el voltaje en el nodo FLEX) y subir de nuevo al soltarlo (sensor recto).

const int PIN_FLEX = 34;

void setup() {
  Serial.begin(115200);
  delay(300);
  Serial.println();
  Serial.println("=== Prueba sensor flex (J3 / IO34) ===");
  Serial.println("Dobla el sensor con la mano y observa el valor.");
  Serial.println("Debe BAJAR al doblar, subir al soltar (sensor recto).");
}

void loop() {
  int valor = analogRead(PIN_FLEX);
  float voltaje = valor * (3.3 / 4095.0);
  Serial.print("ADC: ");
  Serial.print(valor);
  Serial.print("  (~");
  Serial.print(voltaje, 2);
  Serial.println(" V)");
  delay(200);
}
