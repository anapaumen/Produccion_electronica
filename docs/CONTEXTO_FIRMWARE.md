# Contexto de firmware — guante y robot (ESP32)

**Para retomar en otra computadora/sesión:** este documento resume el estado real del código (verificado contra los `.ino` en disco, no contra lo documentado) al 2026-12-01.

## Archivos de código

| Placa | Sketch | Última modificación |
| --- | --- | --- |
| Guante (emisor) | `C:\Users\Ana Paula\Documents\Arduino\mouseconadapparagarra\mouseconadapparagarra.ino` | 2026-11-20 11:33 |
| Robot (receptor) | `C:\Users\Ana Paula\Documents\Arduino\pruebareceptora\pruebareceptora.ino` | 2026-10-22 (sin cambios) |
| Escáner I2C (diagnóstico MPU) | `C:\Users\Ana Paula\Documents\Arduino\i2c_scanner_guante\i2c_scanner_guante.ino` | 2026-11-20 12:19 |

Los tres existen en disco. El escáner I2C se creó el 2026-11-20 específicamente para diagnosticar el MPU6050 dañado (ver más abajo); se conserva aparte del sketch principal para no tocarlo.

Entorno: Arduino-ESP32 **3.3.12**, Partition Scheme **Huge APP** (obligatorio: BLE + ESP-NOW no caben en la partición por defecto). Bibliotecas: `Adafruit_MPU6050`, `ESP32_BLE_Mouse` (T-vK, copia local en `Documents\Arduino\libraries\ESP32_BLE_Mouse`).

## Guante — `mouseconadapparagarra.ino`

Qué hace: lee el MPU6050 (giroscopio, con calibración de offset y corrección de deriva), mueve el cursor por BLE (Air Mouse) proporcional a la velocidad de giro, lee 3 botones y los traduce a clics del mouse, y en paralelo transmite por ESP-NOW (unicast, canal 1, cada 200 ms) un mensaje de texto con las lecturas de giro — hoy es solo diagnóstico, no hay protocolo binario de control (eso es parte de lo pendiente en la guía, sección 11).

**Pines reales en el código (verificados, coinciden con lo documentado):**
- `LEFTBUTTON 32`, `RIGHTBUTTON 33`, `MIDDLEBUTTON 25` — `INPUT_PULLUP`, activo en bajo. **Ya corregidos** (el 2026-11-20 se corrigieron desde 25/32/33 y quedaron funcionando).
- MPU por I2C default (`Wire.begin()` implícito): SDA 21 / SCL 22.
- ESP-NOW: MAC receptora `E0:8C:FE:61:41:40`, canal 1, sin cifrado, unicast.

**⚠️ Discrepancia encontrada con `ESTADO_ACTUAL.md`:** el archivo dice *"Sketch actual: `ENVIAR_CLICS = false`"*, pero en el código real (línea 58) **`ENVIAR_CLICS = true`**. Es decir, los clics del mouse SÍ están habilitados en el sketch actual, no solo el movimiento del cursor. Falta corregir esa línea en `ESTADO_ACTUAL.md` o confirmar con la usuaria si lo cambió a propósito y no se registró.

**Comportamiento del MPU en el código:** si `mpu.begin()` falla al arrancar, no detiene el programa — sigue reintentando cada 2 s (`INTERVALO_REINTENTO_MPU`), imprime "No se encontro el MPU6050..." y dentro del loop reintenta `mpu.begin()` cada 2 s hasta encontrarlo. Esto es justo el síntoma que se vio documentado: "giroZ=0.000 giroX=0.000" fijo cuando `mpuListo=false`. El sketch seguía corriendo con ESP-NOW y BLE normalmente sin el sensor.

**Heartbeat/diagnóstico:** imprime cada 1 s el estado de los 3 pines, cambios acumulados, giroZ/giroX, offsets, y contador de envíos ESP-NOW ok/fallidos — esto es lo que se usó para diagnosticar el MPU.

## Robot — `pruebareceptora.ino`

Solo recibe y muestra mensajes ESP-NOW (texto), con número de secuencia para detectar paquetes perdidos por hueco, RSSI por paquete, y resumen de % de pérdida cada segundo. No controla ningún motor todavía — es exactamente la Fase 4 de la guía ("ESP-NOW sin motores"). Sin cambios desde el 2026-10-22.

## i2c_scanner_guante.ino

Sketch de diagnóstico creado el 2026-11-20 para aislar el problema del MPU (ver `ESTADO_ACTUAL.md`, entrada "2026-11-20 (noche)"): escanea el bus I2C y reporta si algo responde en 0x68/0x69. Con el MPU dañado reportó "Nada respondió en el bus I2C" de forma consistente, lo que — junto con continuidad SDA/SCL buena y voltaje DC con SCL atorado en 0V — llevó a la conclusión de que el módulo físico estaba dañado. **Usado de nuevo el 2026-12-01 sobre la placa nueva del guante (MPU de reemplazo): detecta el MPU en 0x68, estable** — ya se puede pasar al sketch principal.

## Pendientes de firmware (no implementados aún)

- **Protocolo ESP-NOW de control real** (guante→robot): hoy solo se manda texto de diagnóstico. La guía (sección 11.2) propone un paquete binario de 18 bytes (magic, version, flags, session_id, sequence, command_z, command_y, grip, reserved) — no implementado.
- **Robot: control de los 3 actuadores.** Pines ya definidos en `ESTADO_ACTUAL.md` pero sin sketch: `Z_STEP 26`, `Z_DIR 25`, `Z_EN 33` (activo bajo), `Y_STEP 32`, `Y_DIR 27`, `G_AIN1 15`, `G_AIN2 2`, `G_PWM 4`, `ENC_A 34`, `ENC_B 35`. **Nota:** el sentido de los motores puede quedar invertido por el cambio de P1/P2 del 2026-10-24 — corregir DIR en firmware cuando se escriba.
- Sketch de prueba del motorreductor (abrir/cerrar/detener, PWM ≤ 60%, tiempo máximo) — no existe aún.
- Sketch de prueba de cada motor paso a paso (jog, comando "fijar cero", límites por software) — no existe aún.
- Selector de modo MOUSE/ROBOT: SW5 (IO26) es candidato, pero el código del guante no lo lee ni lo usa todavía (solo está definido en `NOTAS_FIRMWARE_GUANTE.md` como "uso por definir").
- Pantalla ST7789 (SCK 18, SDA/MOSI 5, RES 17, DC 16, sin CS): sin código todavía, pendiente en ambos documentos de referencia.
- Lectura del sensor flex (IO34, `analogReadMilliVolts`): sin código todavía en el sketch del guante (el circuito ya está verificado por hardware, falta la lectura/calibración en firmware).

## Episodio MPU6050 dañado (resumen; detalle completo en `ESTADO_ACTUAL.md`)

2026-11-20: tras corregir los pines de botones y subir el código, el MPU dejó de responder (antes de ese cambio sí funcionaba). Diagnóstico con `i2c_scanner_guante.ino` + continuidad + voltaje DC concluyó que el módulo MPU6050 soldado a la placa del guante está dañado (SCL atorado en 0V), no es cableado ni código. La usuaria compró un reemplazo el 2026-11-30.

2026-12-01: al intentar resoldar el MPU nuevo en la placa original, SDA/SCL volvieron a leer LOW de forma fija (mismo síntoma). Se encontró que al resoldar se habían levantado anillos de cobre, dejando varios pines sin continuidad — hipótesis fuerte: GND del módulo flotando/intermitente con VCC/SDA/SCL conectados (corriente por los diodos ESD del chip), causa probable también del primer MPU dañado. La usuaria desoldó todo y **rearmó en una placa nueva**; con continuidad ya confirmada, `i2c_scanner_guante.ino` detectó el MPU en 0x68, estable, y luego se subió `mouseconadapparagarra.ino`: **el Air Mouse completo funciona** (botones + MPU, cursor y clics OK). Episodio cerrado.
