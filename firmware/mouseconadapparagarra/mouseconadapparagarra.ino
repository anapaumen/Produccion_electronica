// nutella
#include <BleMouse.h>
#include <Adafruit_MPU6050.h>
#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>

#define LEFTBUTTON 32
#define RIGHTBUTTON 33
#define MIDDLEBUTTON 25
#define PIN_MODO 26  // SW5: selector Mouse/Garra

// --- Pantalla ST7789 (J1), SPI por software, sin CS (CS=-1 fijo en el
// constructor). BLK fijo a 3.3V por hardware, no se controla desde aqui.
// Resolucion puesta en 240x240 (comun en modulos ST7789 sin CS); si se ve
// mal/incompleta o en blanco, avisar para ajustar ANCHO_PANTALLA/ALTO_PANTALLA
// o probar con tft.init() usando otro rotation.
#define TFT_SCK  18
#define TFT_MOSI 5
#define TFT_RST  17
#define TFT_DC   16
const int ANCHO_PANTALLA = 240;
const int ALTO_PANTALLA = 240;
Adafruit_ST7789 tft = Adafruit_ST7789(-1, TFT_DC, TFT_MOSI, TFT_SCK, TFT_RST);

// Modo 1 = Air Mouse (botones y cursor normales, nada se manda al robot).
// Modo 2 = control del robot (botones NO mueven el mouse; se mandan por
// ESP-NOW: MED cambia el actuador Z->Y->Garra, IZQ=-, DER=+).
// SW5 es un switch momentaneo (confirmado): reposo=HIGH, LOW solo mientras
// se presiona. Por eso se usa como alternador: un toque cambia de modo.
int modoActual = 1;
int lecturaModoAnterior = HIGH;
unsigned long ultimoCambioModo = 0;
const unsigned long DEBOUNCE_MODO_MS = 300;

Adafruit_MPU6050 mpu;
BleMouse bleMouse;

// Sensibilidad del cursor. Ajustaremos este valor al probar.
const float SPEED = 9.0;

// Lectura del sensor cada 10 ms.
const unsigned long INTERVALO_MPU = 10;
unsigned long ultimaLectura = 0; 

float acumuladoX = 0;
float acumuladoY = 0;

float offsetX = 0;
float offsetZ = 0;

// Si el MPU no responde al encender, se reintenta sin detener el programa.
bool mpuListo = false;
unsigned long ultimoIntentoMPU = 0;
const unsigned long INTERVALO_REINTENTO_MPU = 2000;

const float ZONA_MUERTA = 0.02; // rad/s

// Corrección de deriva: si el guante está casi quieto, el offset sigue
// lentamente la lectura para compensar que el giroscopio cambia al calentarse.
const float UMBRAL_QUIETO = 0.06; // rad/s; arriba de esto se considera movimiento
const float ALFA_DERIVA = 0.001;  // a 100 Hz, ~10 s para absorber la deriva

// Última lectura corregida, para imprimirla en el resumen.
float ultimoGiroZ = 0;
float ultimoGiroX = 0;

bool estabaConectado = false;

// Reporte periódico del estado de botones. Si un "soltar" se pierde por
// radio, el siguiente reporte lo corrige en vez de dejar el clic pegado.
unsigned long ultimoReporte = 0;
const unsigned long INTERVALO_HEARTBEAT = 100;

// Número de secuencia para que la receptora detecte paquetes perdidos, y
// conteo de entregas confirmadas (ACK) o fallidas que reporta el callback.
unsigned long secuenciaEnvio = 0;
volatile unsigned long enviosOk = 0;
volatile unsigned long enviosFallidos = 0;

// Diagnóstico de botones: imprime cada cambio de pin y un resumen cada segundo.
// Con ENVIAR_CLICS en false solo se imprime; el cursor sigue funcionando.
const bool ENVIAR_CLICS = true;
const int PINES_BOTON[3] = {LEFTBUTTON, RIGHTBUTTON, MIDDLEBUTTON};
const char *NOMBRES_BOTON[3] = {"IZQ", "DER", "MED"};
int estadoPin[3] = {HIGH, HIGH, HIGH};
unsigned long cambiosPin[3] = {0, 0, 0};
unsigned long ultimoResumen = 0;
const unsigned long INTERVALO_RESUMEN = 1000;

// Comando binario al robot: se manda un paquete corto al presionar un boton
// (ademas del mensaje de texto periodico que ya existia, sin tocarlo).
// boton: 1=IZQ, 2=DER, 3=MED (ver enviarComandoRobot).
struct ComandoRobot {
  uint32_t secuencia;
  uint8_t boton;
};
uint32_t secuenciaComando = 0;
void enviarComandoRobot(uint8_t boton);  // definida mas abajo, despues de espNowListo

void revisarPines(unsigned long ahora) {
  for (int i = 0; i < 3; i++) {
    int lectura = digitalRead(PINES_BOTON[i]);
    if (lectura != estadoPin[i]) {
      estadoPin[i] = lectura;
      cambiosPin[i]++;
      Serial.printf("[%lu ms] %s (pin %d) -> %s\n", ahora, NOMBRES_BOTON[i],
                    PINES_BOTON[i], lectura == LOW ? "PRESIONADO" : "suelto");
      if (lectura == LOW && modoActual == 2) {
        enviarComandoRobot(i + 1);  // 1=IZQ, 2=DER, 3=MED (solo en modo Garra)
      }
    }
  }

  if (ahora - ultimoResumen >= INTERVALO_RESUMEN) {
    ultimoResumen = ahora;
    Serial.printf("Pines: IZQ=%s DER=%s MED=%s | cambios en 1 s: %lu %lu %lu"
                  " | giroZ=%.3f giroX=%.3f | offZ=%.4f offX=%.4f\n",
                  estadoPin[0] == LOW ? "LOW" : "HIGH",
                  estadoPin[1] == LOW ? "LOW" : "HIGH",
                  estadoPin[2] == LOW ? "LOW" : "HIGH",
                  cambiosPin[0], cambiosPin[1], cambiosPin[2],
                  ultimoGiroZ, ultimoGiroX, offsetZ, offsetX);
    Serial.printf("ESP-NOW: enviados=%lu ok=%lu fallidos=%lu\n",
                  secuenciaEnvio, enviosOk, enviosFallidos);
    cambiosPin[0] = cambiosPin[1] = cambiosPin[2] = 0;
  }
}

void calibrarMPU() {
  Serial.println("Calibrando: deja el sensor quieto");

  offsetX = 0;
  offsetZ = 0;

  for (int i = 0; i < 200; i++) {
    sensors_event_t a, g, temp;
    mpu.getEvent(&a, &g, &temp);

    offsetX += g.gyro.x;
    offsetZ += g.gyro.z;

    delay(10);
  }

  offsetX /= 200;
  offsetZ /= 200;

  acumuladoX = 0;
  acumuladoY = 0;

  Serial.println("Calibracion terminada");
}

uint8_t direccionReceptora[] = {
  0xE0, 0x8C, 0xFE, 0x61, 0x41, 0x40
};

bool espNowListo = false;

unsigned long ultimoEnvio = 0;
const unsigned long INTERVALO_ENVIO = 200;

void enviarComandoRobot(uint8_t boton) {
  if (!espNowListo) return;
  ComandoRobot cmd;
  cmd.secuencia = ++secuenciaComando;
  cmd.boton = boton;
  esp_now_send(direccionReceptora, reinterpret_cast<const uint8_t *>(&cmd), sizeof(cmd));
}

void alEnviar(const esp_now_send_info_t *info, esp_now_send_status_t estado) {
  if (estado == ESP_NOW_SEND_SUCCESS) {
    enviosOk++;
  } else {
    enviosFallidos++;
  }
}

void mostrarModoEnPantalla() {
  tft.fillScreen(ST77XX_BLACK);
  tft.setTextSize(4);
  tft.setTextColor(modoActual == 2 ? ST77XX_RED : ST77XX_GREEN);
  tft.setCursor(20, ALTO_PANTALLA / 2 - 20);
  tft.print(modoActual == 2 ? "GARRA" : "MOUSE");
}

void setup() {
  Serial.begin(115200);

  pinMode(LEFTBUTTON, INPUT_PULLUP);
  pinMode(RIGHTBUTTON, INPUT_PULLUP);
  pinMode(MIDDLEBUTTON, INPUT_PULLUP);
  pinMode(PIN_MODO, INPUT_PULLUP);

  tft.init(ANCHO_PANTALLA, ALTO_PANTALLA);
  tft.setRotation(0);
  mostrarModoEnPantalla();

  if (mpu.begin()) {
    mpuListo = true;
    Serial.println("MPU6050 encontrado");
    Serial.println("Coloca el guante quieto para calibrar");

    delay(3000);
    calibrarMPU();
  } else {
    // Sin sensor se sigue corriendo para poder probar ESP-NOW y Bluetooth.
    Serial.println("No se encontro el MPU6050. Sigo sin sensor y reintento cada 2 s");
  }

  // Preparar ESP-NOW sin conectarse a un router.
if (WiFi.mode(WIFI_STA) &&
    esp_wifi_set_channel(1, WIFI_SECOND_CHAN_NONE) == ESP_OK &&
    esp_now_init() == ESP_OK) {

  esp_now_peer_info_t receptor = {};
  memcpy(receptor.peer_addr, direccionReceptora, 6);
  receptor.channel = 1;
  receptor.ifidx = WIFI_IF_STA;
  receptor.encrypt = false;

  if (esp_now_add_peer(&receptor) == ESP_OK &&
      esp_now_register_send_cb(alEnviar) == ESP_OK) {
    espNowListo = true;
    Serial.println("ESP-NOW listo");
  } else {
    Serial.println("ERROR: no se pudo registrar la receptora");
  }

} else {
  Serial.println("ERROR: no se pudo iniciar ESP-NOW");
}

bleMouse.begin();

  ultimaLectura = millis();

  Serial.println("Listo. Puedes conectar el mouse por Bluetooth");
}

void loop() {
  unsigned long ahora = millis();
  bool conectado = bleMouse.isConnected();

  // SW5 es momentaneo (solo da LOW mientras se presiona), asi que se usa
  // como alternador por software: un toque cambia de modo y se queda asi.
  int lecturaModo = digitalRead(PIN_MODO);
  if (lecturaModo == LOW && lecturaModoAnterior == HIGH &&
      (ahora - ultimoCambioModo) > DEBOUNCE_MODO_MS) {
    modoActual = (modoActual == 1) ? 2 : 1;
    ultimoCambioModo = ahora;
    Serial.println(modoActual == 2 ? "Modo: GARRA (botones controlan la garra)"
                                    : "Modo: MOUSE (botones normales)");
    mostrarModoEnPantalla();
  }
  lecturaModoAnterior = lecturaModo;

  revisarPines(ahora);

  // Reiniciar acumuladores cuando cambia la conexión.
  if (conectado != estabaConectado) {
    acumuladoX = 0;
    acumuladoY = 0;

    if (conectado) {
      // release() no envía nada si _buttons ya es 0 (click() lo deja en 0
      // aunque el reporte de soltar se haya perdido). Forzar un reporte limpio.
      bleMouse.release(MOUSE_LEFT | MOUSE_RIGHT | MOUSE_MIDDLE);
      bleMouse.move(0, 0);
      ultimoReporte = ahora;
      Serial.println("Bluetooth conectado");
    } else {
      Serial.println("Bluetooth desconectado. El MPU sigue activo");
    }

    estabaConectado = conectado;
  }

  // Leer el sensor aunque no haya conexión Bluetooth.
  if (ahora - ultimaLectura >= INTERVALO_MPU) {
    ultimaLectura = ahora;

    float giroZ = 0;
    float giroX = 0;

    if (mpuListo) {
      sensors_event_t a, g, temp;
      mpu.getEvent(&a, &g, &temp);

      giroZ = g.gyro.z - offsetZ;
      giroX = g.gyro.x - offsetX;
    } else if (ahora - ultimoIntentoMPU >= INTERVALO_REINTENTO_MPU) {
      ultimoIntentoMPU = ahora;

      if (mpu.begin()) {
        Serial.println("MPU6050 encontrado. Deja el guante quieto para calibrar");
        calibrarMPU();
        mpuListo = true;
      }
    }

    if (fabs(giroZ) < UMBRAL_QUIETO && fabs(giroX) < UMBRAL_QUIETO) {
      offsetZ += giroZ * ALFA_DERIVA;
      offsetX += giroX * ALFA_DERIVA;
    }

    ultimoGiroZ = giroZ;
    ultimoGiroX = giroX;

    if (giroZ > -ZONA_MUERTA && giroZ < ZONA_MUERTA) {
      giroZ = 0;
      acumuladoX = 0;
    }

    if (giroX > -ZONA_MUERTA && giroX < ZONA_MUERTA) {
      giroX = 0;
      acumuladoY = 0;
    }

    // Enviar lecturas aunque el mouse no esté conectado.
if (espNowListo &&
    ahora - ultimoEnvio >= INTERVALO_ENVIO) {

  ultimoEnvio = ahora;

  char mensaje[80];

  if (mpuListo) {
    snprintf(
      mensaje,
      sizeof(mensaje),
      "#%lu Giro Z: %.3f rad/s | Giro X: %.3f rad/s",
      ++secuenciaEnvio,
      giroZ,
      giroX
    );
  } else {
    snprintf(mensaje, sizeof(mensaje), "#%lu SIN MPU", ++secuenciaEnvio);
  }

  esp_err_t resultado = esp_now_send(
    direccionReceptora,
    reinterpret_cast<const uint8_t *>(mensaje),
    strlen(mensaje)
  );

  if (resultado != ESP_OK) {
    Serial.println("No se pudo iniciar el envio");
  }
}

    // Solo enviar movimiento al mouse si está conectado y en modo Mouse.
    if (conectado && modoActual == 1) {
      acumuladoX += giroZ * -SPEED;
      acumuladoY += giroX * -SPEED;

      int pasoX = constrain((int)acumuladoX, -127, 127);
      int pasoY = constrain((int)acumuladoY, -127, 127);

      if (pasoX != 0 || pasoY != 0) {
        bleMouse.move(pasoX, pasoY);
        ultimoReporte = ahora;
      }

      acumuladoX -= pasoX;
      acumuladoY -= pasoY;
    } else {
      acumuladoX = 0;
      acumuladoY = 0;
    }
  }

  // Atender botones sin detener la lectura del sensor (solo en modo Mouse).
  if (conectado && ENVIAR_CLICS && modoActual == 1) {
    // Cada botón sigue el estado real del pin: presionar al bajar, soltar al
    // subir. Mantenerlo presionado arrastra, como un mouse normal.
    const uint8_t BOTONES_MOUSE[3] = {MOUSE_LEFT, MOUSE_RIGHT, MOUSE_MIDDLE};

    for (int i = 0; i < 3; i++) {
      if (estadoPin[i] == LOW) {
        if (!bleMouse.isPressed(BOTONES_MOUSE[i])) {
          bleMouse.press(BOTONES_MOUSE[i]);
          ultimoReporte = ahora;
        }
      } else {
        if (bleMouse.isPressed(BOTONES_MOUSE[i])) {
          bleMouse.release(BOTONES_MOUSE[i]);
          ultimoReporte = ahora;
        }
      }
    }
  }

  if (conectado) {
    if (ahora - ultimoReporte >= INTERVALO_HEARTBEAT) {
      bleMouse.move(0, 0);
      ultimoReporte = ahora;
    }
  }
}
