# Lee esto primero

Guante con ESP32 que funciona como **Air Mouse BLE** (mueve el cursor con un giroscopio, uso previsto en SolidWorks) y como **control inalámbrico por ESP-NOW** de un brazo robótico de 3 actuadores: dos motores paso a paso (giro de base e inclinación de brazo) y una garra de 3 dedos con motorreductor. Proyecto escolar, dos placas propias (guante y robot), ambas ya fabricadas y soldadas.

## Fase actual (resumen)

| Fase | Estado |
| --- | --- |
| 1. Hardware | ✅ Ambas placas armadas (2026-11-20) |
| 2. Comunicación USB | ✅ Ambas cargan programa |
| 3. MPU del guante | ✅ **Completa.** Air Mouse completo probado en la placa nueva: botones + MPU funcionando, cursor y clics OK (2026-12-01) |
| 4. ESP-NOW | ✅ Enlace verificado (0% pérdida); falta el paquete binario |
| 5+. Motores/garra | 🔧 Motores paso a paso Z (P1/U1) e Y (P2/U2) probados girando (2026-12-01); falta la garra y el firmware de control |

## Qué leer según lo que necesites

- `CLAUDE.md` — reglas de la sesión (incluye sincronización con el repo de GitHub: hacer `git pull` antes de empezar, y `commit` + `push` al terminar).
- `ESTADO_ACTUAL.md` — **fuente de verdad**: fase detallada, pendientes de compra/armado, decisiones de diseño vigentes e historial completo fecha por fecha. Si algo aquí no coincide con este archivo, manda `ESTADO_ACTUAL.md` (es el que se actualiza cada sesión).
- `docs/CONTEXTO_ROBOT.md` — hardware de la PCB del robot (conexiones, pines, decisiones de Altium).
- `docs/CONTEXTO_GUANTE.md` — hardware de la PCB del guante (KiCad, flex, alimentación).
- `docs/CONTEXTO_FIRMWARE.md` — estado del firmware de ambos sketches, pines corregidos, pendientes de código.
- `docs/CONTEXTO_PENDIENTES.md` — checklist único y vigente de qué falta comprar/armar/probar ahora mismo.

## Dónde nos quedamos (2026-12-01)

Se cargó el KiCad del guante al repo (`kicad_guante/`) y se revisó: sin errores. Con el MPU viejo, SDA/SCL leían LOW (bus I2C colgado); se encontró que al resoldar se habían levantado anillos de cobre y faltaba continuidad (probable causa de los MPU dañados: GND flotante). La usuaria **rearmó todo en una placa nueva**, confirmó el MPU en 0x68 con `i2c_scanner_guante.ino`, y luego subió `mouseconadapparagarra.ino`: **el Air Mouse completo funciona** (cursor por giroscopio + clics). **Fase 3 cerrada.** En el robot se probaron con éxito los motores Z e Y (VREF ajustado) y se subió el proyecto Altium a `altium_robot/`. **Siguiente paso, robot:** garra (J2, cable armado por función con multímetro) y firmware de jog/cero/límites. **Siguiente paso, guante:** soldar R1 (47 kΩ), C2 (100 nF) y la pantalla (aún sin poner) y programar flex/pantalla. Detalle completo en `ESTADO_ACTUAL.md` (Historial 2026-12-01) y en `docs/chats/2026-12-01_sesion_jordi-pc.md`. Ojo: `ESP32_BLE_Mouse` necesita el parche de `firmware/NOTA_BLE_MOUSE_PARCHE.md`.

> `CLAUDE.md` tiene instrucciones de sincronización con el repo de GitHub (pull al abrir, commit+push al terminar) y de registrar los chats en `docs/chats/` — síguelas siempre para que ambas computadoras vean el mismo estado.
