# Pendientes vigentes (checklist operativo)

Última consolidación: 2026-12-01, a partir de `ESTADO_ACTUAL.md`. Este archivo no repite el historial completo — solo el estado real de cada pendiente ahora mismo, con una nota de por qué. Para la cronología completa, ver `ESTADO_ACTUAL.md` → sección Historial.

## Compras pendientes

- [ ] **MT3608** (módulo boost, LiPo → 5.0V, guante). Confirmado pendiente el 2026-11-20; sin evidencia posterior de compra.
- [ ] **C2 del guante** (100 nF 0805). Mismo estado, pendiente desde 2026-11-20.

No hay más compras pendientes: todo lo demás del robot y del guante está confirmado como adquirido (ver historial 2026-11-16 y 2026-11-20). El MPU6050 de reemplazo **ya se compró** (2026-11-30) — ya no es pendiente de compra, pasa a la lista de armado de abajo.

## Pruebas físicas / armado pendientes

- [x] Soldar el MPU6050 de reemplazo en la placa nueva y correr `i2c_scanner_guante.ino` — confirmado 2026-12-01: aparece en **0x68**, estable.
- [x] Subir `mouseconadapparagarra.ino` y probar botones + MPU juntos en la placa nueva — confirmado 2026-12-01: **Air Mouse completo funciona** (cursor por giroscopio + clics).
- [ ] **Cable del JGA (crítico):** armar la carcasa 1×6 por función con multímetro — VCC → J2 pin 5, GND → J2 pin 2. Sin esto no se puede energizar el motorreductor con seguridad.
- [ ] Probar el encoder del JGA a 3.3V.
- [x] Medir continuidad de los pares de bobinas de **ambos 17HS4401** (motor Z/P1/U1 y motor Y/P2/U2) — confirmado 2026-12-01, pares identificados y conectados correctamente. **Ambos motores probaron girar con éxito** (ver `docs/CONTEXTO_ROBOT.md`). Nota de fiabilidad pendiente de monitorear: EN de U2 flotando, posible jumper a GND si vuelve a fallar intermitente.
- [ ] Confirmar con multímetro que la pata central de SW1 (guante) es la común.
- [ ] Ajustar el MT3608 a 5.0V **antes** de conectarlo a J4, y revisar polaridad de J4. *(Bloqueado hasta comprar el MT3608.)*
- [ ] Robot armado: revisar RSSI con `pruebareceptora` (≈ −60/−70 dBm, 0% pérdida esperado) — la placa no tiene recorte de cobre bajo la antena, por decisión de diseño, así que vale la pena confirmar que no afecta en la práctica.

Ya resuelto (no repetir): continuidad de botones del guante (J5 pines 6-9) — confirmada 2026-11-20, botones funcionando.

## Datos por confirmar

- [ ] Corriente real del JGA trabado (a 12V, fuente limitada, < 1s) — no medido aún.
- [ ] Si el brazo (eje Y) cae al desenergizarse, ¿hace falta una solución mecánica (freno, contrapeso)? Sin probar porque aún no se energizan los motores.
- [ ] Confirmar que la pantalla del guante es efectivamente una ST7789 de 7 pines sin CS (se ha asumido pero no hay confirmación física registrada).

## Firmware pendiente

- [ ] **Guante:** lectura del sensor flex y manejo de la pantalla (ST7789). *Nota de contradicción: `ESTADO_ACTUAL.md` lista "corregir los pines de los botones" como pendiente en la sección Firmware, pero eso **ya está hecho** — los botones quedaron funcionando con los pines corregidos (IZQ 32, DER 33, RUEDA 25), confirmado el 2026-11-20. Solo falta flex y pantalla.*
- [ ] **Robot:** confirmar pines de la garra (`G_AIN1 15`, `G_PWM 4`) en el sketch; el sentido de los motores de Z/Y puede haber quedado invertido por el cambio de P1/P2 — corregir DIR en firmware si aplica.
- [ ] Sketch de prueba del motorreductor de la garra (abrir / cerrar / detener, PWM ≤ 60%, con tiempo máximo de actuación).
- [x] Sketch mínimo de prueba de giro para motor Z — `firmware/prueba_motor_z_p1/prueba_motor_z_p1.ino` (2026-12-01): habilita el driver, da 400 pasos lentos al escribir `g` en el Monitor Serie, y deshabilita el driver otra vez. **Probado en hardware real 2026-12-01: el motor giró, consumo bajo (0.01–0.02 A), sin calentamiento.** Pendiente: jog manual más completo (ambos sentidos, velocidad variable), comando "fijar cero", límites por software, y repetir para motor Y (P2/U2).
- [ ] Selector de modo MOUSE/ROBOT: falta implementarlo, SW5 (IO26) es el candidato.
- [ ] ESP-NOW: implementar el paquete binario definido en la guía (`docs/Guia_programacion_guante_y_garra_ESP32.md`) — hoy el enlace solo se probó con mensajes de texto (0% pérdida).

## Nota sobre la sección "Antes de pedir a JLC" de ESTADO_ACTUAL.md

Esa sección tiene varios ítems marcados `[ ]` (abiertos) que en realidad ya quedaron resueltos: "aplicar cambios en esquemático/layout", "Gerbers, BOM y CPL del robot" y "vista previa de ensamblado de JLC". Se sabe que están resueltos porque ambas placas **ya se pagaron** (2026-11-04), **se aprobaron las vistas previas** (2026-11-10) y **llegaron ya fabricadas y completamente armadas** (2026-11-20) — no se puede fabricar sin Gerbers/BOM/CPL completos ni sin aprobar la vista previa. No se corrigieron los checkboxes en `ESTADO_ACTUAL.md` porque no era parte de esta tarea (se dejó esa edición a otro proceso en paralelo); se deja esta nota para que no se interprete como trabajo pendiente real.

## Siguiente acción más urgente

**(Actualizado 2026-12-01, robot)** Los dos motores paso a paso ya están conectados y probados con éxito: Motor Z (P1/U1, VREF ~0.257V) y Motor Y (P2/U2, VREF ~0.24V), ambos giran bien, bajo consumo, sin calentamiento. Sigue: la garra (J2, cable armado por función con multímetro — crítico, aún no se toca), y firmware más completo (jog manual en ambos sentidos, comando "fijar cero", límites por software, y resolver el posible EN flotando de U2 si vuelve a fallar intermitente).

**(2026-12-01, guante)** El Air Mouse completo ya funciona en la placa nueva del guante (botones + MPU, cursor y clics). Fase 3 cerrada. Sigue: soldar R1 (47 kΩ), C2 (100 nF) y la pantalla (aún sin poner en la placa nueva) y programar flex/pantalla. Ver `ESTADO_ACTUAL.md` → Historial 2026-12-01.
