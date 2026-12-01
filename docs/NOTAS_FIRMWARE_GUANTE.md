# Notas para el firmware del guante (de la revisión de la PCB del guante, 2026-10-24)

Fuente: `esquematico/GUANTE_conexiones_2026-10-24.md`. Se supone una **ESP32 DevKit V1 de 30 pines**; si la usuaria confirma otra placa, revisar la tabla.

## Pines según la PCB del guante

| Señal | GPIO | Notas |
|---|---|---|
| BTN_IZQ (clic izquierdo) | **32** | `INPUT_PULLUP`, activo en bajo |
| BTN_D (clic derecho) | **33** | `INPUT_PULLUP`, activo en bajo |
| BTN_RUEDA (clic medio) | **25** | `INPUT_PULLUP`, activo en bajo |
| SW5 | 26 | `INPUT_PULLUP`. Uso por definir; candidato a selector MOUSE/ROBOT |
| FLEX | 34 | Solo entrada, ADC1 (funciona junto con BLE/WiFi). Divisor con R1 (tras la corrección, R1 a GND) |
| MPU SDA / SCL | 21 / 22 | `Wire.begin()` por defecto; dirección 0x68 (AD0 sin conectar) |
| Pantalla SCK | 18 | SPI; el módulo no tiene CS |
| Pantalla SDA (MOSI) | 5 | Pin de arranque (strapping), pero como salida de datos no da problema |
| Pantalla RES | 17 | |
| Pantalla DC | 16 | |
| Pantalla BLK | — | Fijo a 3.3V: la luz de fondo siempre está encendida |

## Cambios pendientes en `mouseconadapparagarra.ino`

- **Los botones no coinciden con la PCB.** El sketch tiene `LEFTBUTTON 25`, `RIGHTBUTTON 32`, `MIDDLEBUTTON 33`; según la PCB debe ser **`LEFTBUTTON 32`, `RIGHTBUTTON 33`, `MIDDLEBUTTON 25`**.
- Pantalla: todavía no hay código. Indicar los pines del SPI (18/5) y RES/DC (17/16) en la biblioteca que se use.
- Flex: leer IO34 con `analogRead` y calibrar los valores extendido y doblado.

## Notas de la revisión de 5 agentes (2026-10-24)

- **Pantalla ST7789 sin CS:** `CS = -1` y **SPI modo 3** (algunos ejemplos usan `SPI_MODE2`; probar). MOSI 5, SCK 18, DC 16, RST 17.
- I2C: `Wire.begin(21, 22)`. El GY-521 ya trae pull-ups y la dirección es 0x68.
- Botones: `INPUT_PULLUP` en 32, 33, 25 y 26. SW5 (IO26) todavía no se usa en el código.
- IO5 genera algo de actividad al arrancar: la pantalla puede mostrar basura un momento; es normal.

## Sensor flex (revisión de 3 agentes, 2026-10-24: el circuito FUNCIONA)

- **Circuito:** 3.3V → flex → FLEX (IO34) → R1 47 kΩ → GND. Al doblar el dedo, el voltaje baja.
- **Valores esperados con el flex de 2.2"** (≈25 kΩ plano / ≈100 kΩ doblado): ≈2.1 V plano y ≈1.0–1.6 V doblado.
- **Lectura:**
  - usar `analogReadMilliVolts(34)`, que viene calibrado de fábrica;
  - la atenuación de 11 dB ya es la de por defecto;
  - promediar 16–32 muestras o usar un filtro EMA.
- **Calibración por usuario:** guardar los mV con la mano abierta y con la mano cerrada. Umbral en el punto medio, con histéresis de ±10 %. No usar valores fijos: los flex varían ±30 % entre piezas.
- **Sensor desconectado o cable roto:** la lectura cae a ≈0 V. Si es < 300 mV, tratarlo como "sensor ausente" (no se confunde con doblado, que nunca baja de ~0.9 V).
- **Ruido:** el ADC del ESP32 usa una referencia interna, así que el rizado del 3.3 V por el BLE entra en la lectura. Se compensa promediando.
- **Mecánica:** las pestañas del flex se rompen fácil. Ponerles alivio de tensión (termocontráctil o pegamento) y doblarlo con la cara impresa hacia afuera.
