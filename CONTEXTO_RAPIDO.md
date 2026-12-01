# Lee esto primero

Guante con ESP32 que funciona como **Air Mouse BLE** (mueve el cursor con un giroscopio, uso previsto en SolidWorks) y como **control inalámbrico por ESP-NOW** de un brazo robótico de 3 actuadores: dos motores paso a paso (giro de base e inclinación de brazo) y una garra de 3 dedos con motorreductor. Proyecto escolar, dos placas propias (guante y robot), ambas ya fabricadas y soldadas.

## Fase actual (resumen)

| Fase | Estado |
| --- | --- |
| 1. Hardware | ✅ Ambas placas armadas (2026-11-20) |
| 2. Comunicación USB | ✅ Ambas cargan programa |
| 3. MPU del guante | 🔧 Botones ya funcionan; el MPU6050 original se dañó, se compró reemplazo (2026-11-30), falta soldarlo y probar |
| 4. ESP-NOW | ✅ Enlace verificado (0% pérdida); falta el paquete binario |
| 5+. Motores/garra | ⏭ Pendiente |

## Qué leer según lo que necesites

- `CLAUDE.md` — reglas de la sesión (incluye sincronización con el repo de GitHub: hacer `git pull` antes de empezar, y `commit` + `push` al terminar).
- `ESTADO_ACTUAL.md` — **fuente de verdad**: fase detallada, pendientes de compra/armado, decisiones de diseño vigentes e historial completo fecha por fecha. Si algo aquí no coincide con este archivo, manda `ESTADO_ACTUAL.md` (es el que se actualiza cada sesión).
- `docs/CONTEXTO_ROBOT.md` — hardware de la PCB del robot (conexiones, pines, decisiones de Altium).
- `docs/CONTEXTO_GUANTE.md` — hardware de la PCB del guante (KiCad, flex, alimentación).
- `docs/CONTEXTO_FIRMWARE.md` — estado del firmware de ambos sketches, pines corregidos, pendientes de código.
- `docs/CONTEXTO_PENDIENTES.md` — checklist único y vigente de qué falta comprar/armar/probar ahora mismo.

## Dónde nos quedamos (2026-11-30)

El 2026-11-20, con las placas ya armadas, se confirmó que los botones del guante funcionan correctamente. En esa misma sesión el módulo MPU6050 de la placa dejó de responder (diagnóstico completo: SCL atorado cerca de 0V, descartado cableado/código/soldadura) — quedó dañado, probablemente por manipulación/estática mientras se revisaban los botones. El 2026-11-30 la usuaria compró el módulo de reemplazo. **Falta:** soldarlo a la placa y volver a correr `i2c_scanner_guante.ino` para confirmar que se detecta en 0x68 antes de retomar el sketch principal.

> `CLAUDE.md` tiene instrucciones de sincronización con el repo de GitHub (pull al abrir, commit+push al terminar) — síguelas siempre para que ambas computadoras vean el mismo estado.
