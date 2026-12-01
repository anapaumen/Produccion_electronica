#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>
#include <string.h>
#include <stdlib.h>


// Usaremos también el canal 1 en el guante.
const uint8_t CANAL = 1;

// Mensajes de texto para esta prueba, no para controlar motores.
struct Mensaje {
  char texto[81];
  int rssi;
};

QueueHandle_t buzon;

// Conteo por número de secuencia ("#123 ..."): recibidos y huecos.
volatile unsigned long recibidos = 0;
volatile unsigned long perdidos = 0;
volatile unsigned long ultimaSecuencia = 0;

unsigned long ultimoResumen = 0;
const unsigned long INTERVALO_RESUMEN = 1000;

// Se ejecuta cuando llega un paquete.
void recibirDatos(const esp_now_recv_info_t *info,
                  const uint8_t *datos,
                  int longitud) {
  if (longitud <= 0 || longitud > 80) {
    return;
  }

  Mensaje mensaje = {};
  memcpy(mensaje.texto, datos, longitud);
  mensaje.texto[longitud] = '\0';
  mensaje.rssi = info->rx_ctrl->rssi;

  if (mensaje.texto[0] == '#') {
    unsigned long secuencia = strtoul(mensaje.texto + 1, nullptr, 10);

    // Si la secuencia baja, el guante se reinició: empezar de nuevo.
    if (secuencia > ultimaSecuencia + 1 && ultimaSecuencia != 0) {
      perdidos += secuencia - ultimaSecuencia - 1;
    }
    ultimaSecuencia = secuencia;
  }
  recibidos++;

  // Guardar el mensaje para mostrarlo desde loop().
  xQueueOverwrite(buzon, &mensaje);
}

void detenerPorError(const char *texto) {
  Serial.println(texto);

  while (true) {
    delay(100);
  }
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  buzon = xQueueCreate(1, sizeof(Mensaje));

  if (buzon == nullptr) {
    detenerPorError("ERROR: no se pudo crear el buzon");
  }

  if (!WiFi.mode(WIFI_STA)) {
    detenerPorError("ERROR: no se pudo iniciar Wi-Fi");
  }

  if (esp_wifi_set_channel(CANAL, WIFI_SECOND_CHAN_NONE)
      != ESP_OK) {
    detenerPorError("ERROR: no se pudo configurar el canal");
  }

  if (esp_now_init() != ESP_OK) {
    detenerPorError("ERROR: no se pudo iniciar ESP-NOW");
  }

  if (esp_now_register_recv_cb(recibirDatos) != ESP_OK) {
    detenerPorError("ERROR: no se pudo registrar la recepcion");
  }

  Serial.print("MAC de esta placa: ");
  Serial.println(WiFi.macAddress());
  Serial.println("Canal: 1");
  Serial.println("Receptora lista. Esperando mensajes del guante...");
}

void loop() {
  Mensaje mensaje;

  if (xQueueReceive(buzon, &mensaje, 0) == pdTRUE) {
    Serial.printf("Recibido (RSSI %d dBm): %s\n", mensaje.rssi, mensaje.texto);
  }

  unsigned long ahora = millis();
  if (ahora - ultimoResumen >= INTERVALO_RESUMEN) {
    ultimoResumen = ahora;
    unsigned long total = recibidos + perdidos;
    Serial.printf("Resumen: recibidos=%lu perdidos=%lu (%.1f%% perdida)\n",
                  recibidos, perdidos,
                  total ? 100.0 * perdidos / total : 0.0);
  }
}
