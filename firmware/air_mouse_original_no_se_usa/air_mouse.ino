#include <BleMouse.h>
#include <Adafruit_MPU6050.h>

#define LEFTBUTTON 32
#define RIGHTBUTTON 33
#define MIDDLEBUTTON 25
#define SPEED 5

Adafruit_MPU6050 mpu;
BleMouse bleMouse;

bool sleepMPU = true;
long mpuDelayMillis;

float acumuladoX = 0;
float acumuladoY = 0;

float offsetX = 0;
float offsetZ = 0;

const float ZONA_MUERTA = 0.02; // rad/s

void setup() {
  Serial.begin(115200);

  pinMode(LEFTBUTTON, INPUT_PULLUP);
  pinMode(RIGHTBUTTON, INPUT_PULLUP);
  pinMode(MIDDLEBUTTON, INPUT_PULLUP);

  bleMouse.begin();

  delay(1000);
  // Try to initialize MPU!
  if (!mpu.begin()) {
    Serial.println("Failed to find MPU6050 chip");
    while (1) {
      delay(10);
    }
  }
  Serial.println("MPU6050 Found!");

  //Sleep MPU library till Bluetooth is connected as it seems to interrupt connection
  mpu.enableSleep(sleepMPU);
}

void loop() {
  if (bleMouse.isConnected()) {
    if (sleepMPU) {
      delay(3000);
      Serial.println("MPU6050 awakened!");
      sleepMPU = false;
      mpu.enableSleep(sleepMPU);
      delay(500);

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

    sensors_event_t a, g, temp;
    mpu.getEvent(&a, &g, &temp);

    // Depending on how you connected the MPU6050
    // You might need to swap these axeses or make them positive or negative
    // Acumular incluso los movimientos pequeños.
    // Restar el error medido cuando estaba quieto.
    float giroZ = g.gyro.z - offsetZ;
    float giroX = g.gyro.x - offsetX;

    // Ignorar pequeñas variaciones alrededor de cero.
    if (giroZ > -ZONA_MUERTA && giroZ < ZONA_MUERTA) {
      giroZ = 0;
      acumuladoX = 0;
    }

    if (giroX > -ZONA_MUERTA && giroX < ZONA_MUERTA) {
      giroX = 0;
      acumuladoY = 0;
    }

    acumuladoX += giroZ * -SPEED;
    acumuladoY += giroX * -SPEED;

    // Extraer los pasos enteros.
    int pasoX = constrain((int)acumuladoX, -127, 127);
    int pasoY = constrain((int)acumuladoY, -127, 127);

    // Enviar el movimiento.
    if (pasoX != 0 || pasoY != 0) {
      bleMouse.move(pasoX, pasoY);
    }

    // Conservar la parte decimal para la siguiente lectura.
    acumuladoX -= pasoX;
    acumuladoY -= pasoY;

    if (!digitalRead(LEFTBUTTON)) {
      Serial.println("Left click");
      bleMouse.click(MOUSE_LEFT);
      delay(50);
    }

    if (!digitalRead(RIGHTBUTTON)) {
      Serial.println("Right click");
      bleMouse.click(MOUSE_RIGHT);
      delay(500);
    }

    if (!digitalRead(MIDDLEBUTTON)) {
    bleMouse.press(MOUSE_MIDDLE);
  } else {
    bleMouse.release(MOUSE_MIDDLE);
  }
  }
}