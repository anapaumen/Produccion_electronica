// nutella
// Robot: recibe comandos del guante por ESP-NOW y mueve Z, Y y la garra.
// Junta la logica ya probada de prueba_motor_z_p1.ino, prueba_motor_y_p2.ino,
// prueba_motor_garra.ino y la recepcion ESP-NOW de pruebareceptora.ino.
// Tambien acepta los mismos comandos por teclado (Monitor Serie) que
// control_tres_actuadores.ino, para poder probar sin el guante.
//
// Control desde el guante (SW5 en modo 2 = Robot; boton IZQ/DER/MED):
//   MED = cambia el actuador seleccionado: Z -> Y -> Garra -> Z ...
//   IZQ = accion negativa del actuador seleccionado (atras / cerrar)
//   DER = accion positiva del actuador seleccionado (adelante / abrir)
//   (en modo 1 del guante -Air Mouse- no se manda nada al robot)
//
// Control por teclado (igual que control_tres_actuadores.ino):
//   1=Z adelante  2=Z atras  
//   3=Y adelante  4=Y atras
//   5=Garra abrir 6=Garra cerrar  0=Garra detener
//
// Advertencia: mueve un actuador a la vez (desde el guante o el teclado) y
// espera a que termine antes del siguiente comando.

#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>
#include <string.h>

const uint8_t CANAL = 1;

// --- Motor Z (DRV8825 U1) ---
const int Z_STEP = 26;
const int Z_DIR  = 25;
const int Z_EN   = 33;  // activo en bajo

// --- Motor Y (DRV8825 U2, sin EN: siempre habilitado) ---
const int Y_STEP = 32;
const int Y_DIR  = 27;

const int PASOS = 400;
const int RETARDO_US = 2000;

// --- Garra (TB6612FNG U3) ---
const int G_AIN1 = 15;
const int G_AIN2 = 2;
const int G_PWM  = 4;
const int G_PWM_DUTY = 153;              // 60% de 255
const unsigned long G_MAX_RUN_MS = 400;  // recorrido corto por pulso; repetir el boton para mas

unsigned long garraInicio = 0;
bool garraMoviendo = false;

// 0=Z, 1=Y, 2=Garra
int actuadorSeleccionado = 0;
const char *NOMBRES_ACT[3] = {"Z", "Y", "GARRA"};

// --- Paquete que manda el guante al presionar un boton ---
// boton: 1=IZQ, 2=DER, 3=MED
struct ComandoRobot {
  uint32_t secuencia;
  uint8_t boton;
};

// --- Mensaje de texto de diagnostico (giroZ/giroX), compatible con lo que
// ya mandaba el guante antes de este cambio ---
struct MensajeTexto {
  char texto[81];
  int rssi;
};

QueueHandle_t buzonComando;
QueueHandle_t buzonTexto;

volatile unsigned long recibidos = 0;
unsigned long ultimaSecuenciaComando = 0;

void recibirDatos(const esp_now_recv_info_t *info, const uint8_t *datos, int longitud) {
  if (longitud == sizeof(ComandoRobot)) {
    ComandoRobot cmd;
    memcpy(&cmd, datos, sizeof(cmd));
    xQueueOverwrite(buzonComando, &cmd);
  } else if (longitud > 0 && longitud <= 80) {
    MensajeTexto m = {};
    memcpy(m.texto, datos, longitud);
    m.texto[longitud] = '\0';
    m.rssi = info->rx_ctrl->rssi;
    xQueueOverwrite(buzonTexto, &m);
  }
  recibidos++;
}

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
  digitalWrite(Z_EN, LOW);
  delay(5);
  moverStepper(Z_STEP, Z_DIR, adelante);
  digitalWrite(Z_EN, HIGH);
}

void moverY(bool adelante) {
  Serial.println(adelante ? "Y adelante..." : "Y atras...");
  moverStepper(Y_STEP, Y_DIR, adelante);
}

void garraDetener() {
  digitalWrite(G_AIN1, LOW);
  digitalWrite(G_AIN2, LOW);
  ledcWrite(G_PWM, 0);
  garraMoviendo = false;
}

void garraMover(bool abrir) {
  digitalWrite(G_AIN1, abrir ? HIGH : LOW);
  digitalWrite(G_AIN2, abrir ? LOW : HIGH);
  ledcWrite(G_PWM, G_PWM_DUTY);
  garraInicio = millis();
  garraMoviendo = true;
  Serial.println(abrir ? "Garra abriendo..." : "Garra cerrando...");
}

void procesarComandoGuante(const ComandoRobot &cmd) {
  if (cmd.secuencia == ultimaSecuenciaComando) return;  // evita repetir si llega duplicado
  ultimaSecuenciaComando = cmd.secuencia;

  if (cmd.boton == 3) {
    actuadorSeleccionado = (actuadorSeleccionado + 1) % 3;
    Serial.printf("Actuador seleccionado: %s\n", NOMBRES_ACT[actuadorSeleccionado]);
    return;
  }

  bool positivo = (cmd.boton == 2);
  if (cmd.boton != 1 && cmd.boton != 2) return;

  switch (actuadorSeleccionado) {
    case 0: moverZ(positivo); break;
    case 1: moverY(positivo); break;
    case 2: garraMover(positivo); break;
  }
}

void procesarComandoTeclado(char c) {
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

void setup() {
  Serial.begin(115200);
  delay(1000);

  pinMode(Z_STEP, OUTPUT);
  pinMode(Z_DIR, OUTPUT);
  pinMode(Z_EN, OUTPUT);
  digitalWrite(Z_EN, HIGH);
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

  buzonComando = xQueueCreate(1, sizeof(ComandoRobot));
  buzonTexto = xQueueCreate(1, sizeof(MensajeTexto));

  if (!WiFi.mode(WIFI_STA)) { Serial.println("ERROR: WiFi"); while (true) delay(100); }
  if (esp_wifi_set_channel(CANAL, WIFI_SECOND_CHAN_NONE) != ESP_OK) { Serial.println("ERROR: canal"); while (true) delay(100); }
  if (esp_now_init() != ESP_OK) { Serial.println("ERROR: esp_now_init"); while (true) delay(100); }
  if (esp_now_register_recv_cb(recibirDatos) != ESP_OK) { Serial.println("ERROR: callback"); while (true) delay(100); }

  Serial.print("MAC de esta placa: ");
  Serial.println(WiFi.macAddress());
  Serial.println("Canal: 1");
  Serial.println("Robot listo. Esperando al guante...");
  Serial.println("Guante (modo 2): MED cambia actuador (Z->Y->Garra), IZQ=-, DER=+");
  Serial.println("Teclado: 1/2=Z 3/4=Y 5/6=Garra 0=detener garra");
}

void loop() {
  ComandoRobot cmd;
  if (xQueueReceive(buzonComando, &cmd, 0) == pdTRUE) {
    procesarComandoGuante(cmd);
  }

  MensajeTexto mt;
  if (xQueueReceive(buzonTexto, &mt, 0) == pdTRUE) {
    Serial.printf("Texto (RSSI %d): %s\n", mt.rssi, mt.texto);
  }

  if (Serial.available()) {
    procesarComandoTeclado(Serial.read());
  }

  if (garraMoviendo && millis() - garraInicio > G_MAX_RUN_MS) {
    Serial.println("Garra: tiempo maximo alcanzado.");
    garraDetener();
  }
}
