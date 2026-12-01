# Contexto: Hardware del guante (ESP32 + PCB flexible KiCad)

> Generado 2026-11-30/12-01 para que una sesión nueva de Claude (en otra computadora) retome el proyecto sin releer todo el historial. Fuentes: `esquematico/GUANTE_conexiones_2026-10-24.md`, `docs/REVISION_PCB_GUANTE_5_agentes_2026-10-24.md`, `docs/NOTAS_FIRMWARE_GUANTE.md`, `ESTADO_ACTUAL.md`.

## 1. Placa y pines (ESP32 DOIT DevKit V1, 30 pines, en J5/J6)

| Señal | GPIO | Notas |
|---|---|---|
| BTN_IZQ (clic izq.) | 32 | `INPUT_PULLUP`, activo en bajo |
| BTN_D (clic der.) | 33 | `INPUT_PULLUP`, activo en bajo |
| BTN_RUEDA (clic medio) | 25 | `INPUT_PULLUP`, activo en bajo |
| SW5 (selector de modo) | 26 | `INPUT_PULLUP`; candidato a selector MOUSE/ROBOT, aún no usado en código |
| FLEX | 34 | Solo entrada (ADC1, compatible con BLE/WiFi) |
| MPU SDA / SCL | 21 / 22 | `Wire.begin()` por defecto; dirección 0x68 |
| Pantalla SCK / SDA(MOSI) / RES / DC | 18 / 5 / 17 / 16 | SPI, sin pin CS (ST7789 de 7 pines) |
| Pantalla BLK | — | Fija a 3.3V, luz de fondo siempre encendida |

J5 pin 1 (EN) queda del lado de la antena; J6 pin 1 (3V3) del lado del USB — corren en sentidos opuestos, revisar huella al soldar.

## 2. Cadena de alimentación

`LiPo 1S → TP4056 (con protección) → MT3608 (boost a 5.0V) → J4 (pin1 = +, pin2 = GND) → SW1 → VIN de la ESP32`

- **SW1** (interruptor deslizante SPDT): huella con pads en orden físico **3–1–2**, pin 1 al **centro = común**. Cableado correcto: **pin 1 (centro) → VIN (J5 pin 15)**, **pin 3 → J4 pin 1 (batería +)**, pin 2 sin conectar. (Error real que hubo y ya se corrigió: antes VIN y batería estaban en los dos extremos y el común nunca los unía.)
- J4 pin 2 → GND, J4 pin 1 → SW1 pin 3 (error real corregido: J4 no tenía GND en el md original).
- SW1 apagado **no** desconecta el TP4056 ni el MT3608 de la LiPo → desconectar la batería si se va a guardar el guante.
- Antes de conectar el MT3608 a J4: **ajustarlo a 5.0V** con un trimpot y confirmar la polaridad del cable de J4.
- Al programar por USB con la batería puesta: la DevKit suele traer un diodo en VBUS; conviene SW1 apagado al programar (comprobar con multímetro en modo diodo si hay dudas).

## 3. Sensores y periféricos

**Sensor flex (J3, funciona — revisado por 3 agentes):**
Circuito: `3.3V → flex → FLEX (IO34) → R1 47kΩ → GND`, más `C2 100nF 0805` de FLEX a GND (filtro). Al doblar el dedo baja el voltaje. Con flex de 2.2": ≈2.1V plano, ≈1.0–1.6V doblado. Leer con `analogReadMilliVolts(34)`, promediar 16–32 muestras, calibrar por usuario (mano abierta/cerrada) con histéresis ±10%. Lectura <300mV = sensor ausente/cable roto.

**MPU6050 (J2, módulo inercial):** alimentado a 3.3V, dirección 0x68 (AD0 sin conectar), pull-ups ya en el módulo GY-521.
⚠️ **Estado actual (ver `ESTADO_ACTUAL.md`, historial 2026-11-20/30): el módulo que traía la placa armada se dañó** (SCL atorado cerca de 0V, diagnosticado con escáner I2C + continuidad + voltaje DC, descartando cableado/soldadura/código). Se compró un reemplazo (2026-11-30), **pendiente soldarlo** y volver a correr `Documents\Arduino\i2c_scanner_guante\i2c_scanner_guante.ino` para confirmar 0x68 antes de probar el sketch principal.

**Pantalla (J1):** ST7789 de 7 pines, **sin CS** (`CS = -1`, probar SPI modo 2 o 3). Confirmar que es ese modelo y no un OLED con CS en el pin 7.

**Botones (SW2–SW5):** huella corresponde a los botones que tiene la usuaria (confirmado). Continuidad verificada en la placa armada (ver abajo).

## 4. PCB flexible (decisión final, ya fabricada)

- **Opción B elegida:** flex (FPC) con refuerzo FR4, palma rígida y dedos flexibles (JLC no hace rigid-flex).
- **Tamaño final: 71.5 × 176.25 mm** (81.5 × 186.25 mm con rieles de ensamblado). No se redujo: acortarla no deja espacio entre botones del dedo medio para doblarlo.
- **Refuerzo FR4: 0.2 mm**, en TOP (lado de componentes, THT), dibujado en capa User.1, con 68 aberturas alineadas a los PTH + ventanas para R1, C2 y C1 (SMD).
- **Fabricación:** JLC Flex, substrate 25 µm, 2 capas, cobre 0.5 oz, coverlay amarillo PI 12.5/AD 15, ENIG 1U", Electro-deposited, **sin ensamblado de JLC** (decisión final 2026-11-02) → R1, C2 y C1 se sueldan a mano.
- Pistas 0.4 mm en todo el guante (aguanta ~1 A; consumo pico ~0.5 A). Sin recorte de cobre de antena.
- **DRC final: 0 errores, 0 avisos, 0 sin conectar** (2026-11-02). Pedido pagado (2026-11-04), aprobado y en fabricación desde 2026-11-10.
- Validado por hasta 5 rondas de revisión con múltiples agentes (diámetros de aberturas, ventanas de C1, estado de KiCad, opciones del pedido) — todas cerradas, sin bloqueantes.

## 5. Estado de compra y armado (al 2026-11-30)

- **Ya tiene:** LiPo 1S, TP4056, J1–J6, SW1, SW5, botones SW2–SW4, pantalla ST7789, sensor flex, C1 (470µF ~Ø8), R1 (47kΩ), ambos ESP32, y ahora el **MPU6050 de reemplazo**.
- **Único pendiente de compra:** C2 (100nF 0805) y MT3608 (boost LiPo→5.0V).
- **Placa física:** llegó armada y soldada (2026-11-20).
- **Botones: confirmado que funcionan** (continuidad en J5 pines 6/7/8/9, probada 2026-11-20).
- **MPU6050: episodio cerrado.** Original dañado → reemplazo soldado en una placa nueva del guante (resoldar en la original levantó pads de cobre) → confirmado por `i2c_scanner_guante.ino` en 0x68 → **Air Mouse completo probado y funcionando** (botones + MPU, cursor y clics) (2026-12-01).

## 6. Pendientes "al armar" específicos del guante

1. Confirmar con multímetro que la pata central de SW1 es la común (antes de dar por bueno el cableado de la sección 2).
2. Ajustar el MT3608 a 5.0V **antes** de conectarlo a J4 (cuando se compre).
3. ✅ MPU6050 de reemplazo soldado en placa nueva; Air Mouse completo probado con `mouseconadapparagarra.ino` y funcionando (botones + MPU, cursor y clics) (2026-12-01).
4. Firmware pendiente (ver `docs/NOTAS_FIRMWARE_GUANTE.md`): confirmar pines de botones ya corregidos en el sketch, implementar lectura de pantalla y de flex, definir uso de SW5.

## 7. Nota de consistencia entre documentos fuente

`esquematico/GUANTE_conexiones_2026-10-24.md` tiene un cuerpo generado automáticamente con **errores conocidos y ya señalados dentro del mismo archivo** (nota al inicio y nota al final, con fecha 2026-10-24): el cuerpo dice R1 = 10kΩ a +3.3V y SW1 cableado a J4/J5 de forma que nunca conecta la batería a VIN; las notas correctoras (que son las vigentes) dicen R1 = 47kΩ a GND y el cableado real de SW1 descrito en la sección 2 de este documento. No se encontró ninguna contradicción **nueva** más allá de esta, que ya estaba documentada y resuelta. `ESTADO_ACTUAL.md`, la revisión de 5 agentes y las notas de firmware coinciden entre sí en todos los valores (pines, R1=47kΩ, SW1, tamaño de la placa, estado de compra).
