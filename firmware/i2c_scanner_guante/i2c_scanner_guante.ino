// Escaner I2C de diagnostico (temporal). Busca el MPU6050 en SDA=21, SCL=22.
#include <Wire.h>

void setup() {
  Serial.begin(115200);
  delay(1000);
  Wire.begin(21, 22);
  Serial.println("Escaneando bus I2C...");
}

void loop() {
  int encontrados = 0;

  for (byte direccion = 1; direccion < 127; direccion++) {
    Wire.beginTransmission(direccion);
    byte error = Wire.endTransmission();

    if (error == 0) {
      Serial.printf("Dispositivo encontrado en 0x%02X", direccion);
      if (direccion == 0x68) Serial.print("  <-- MPU6050 (AD0 a GND o sin conectar)");
      if (direccion == 0x69) Serial.print("  <-- MPU6050 (AD0 a 3.3V)");
      Serial.println();
      encontrados++;
    }
  }

  if (encontrados == 0) {
    Serial.println("Nada respondio en el bus I2C.");
  }

  Serial.println("---");
  delay(2000);
}
