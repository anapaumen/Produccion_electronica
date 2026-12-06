# Estado actual del proyecto

**Última actualización:** 2026-12-06 — **proyecto dado por terminado por la usuaria** (ver Historial para el estado final y los pendientes que quedaron sin resolver).

## Fase actual

Según las fases de la guía (`docs/Guia_programacion_guante_y_garra_ESP32.md`, sección 13):

| Fase | Estado |
| --- | --- |
| 1. Hardware y versiones | ✅ **Guante y robot:** placas llegadas y **completamente soldadas/armadas** (2026-11-20). Falta comprar solo C2 (guante, 100 nF 0805) y MT3608 |
| 2. Dos placas por USB | ✅ Ambas cargan programa; MAC de la receptora conocida |
| 3. MPU | ✅ **Completa.** Botones y MPU funcionando juntos en la placa nueva del guante: se subió `mouseconadapparagarra.ino`, se probó el Air Mouse completo (cursor por giroscopio + clics) y **funciona** (2026-12-01) |
| 4. ESP-NOW sin motores | ✅ Enlace verificado con mensajes de texto (0 % pérdida). Falta implementar el paquete binario de la guía |
| 5. Motor DC aislado | ✅ Garra (JGA + TB6612FNG en U3) probada: abre, cierra y se detiene por comando, corriente y temperatura normales (2026-12-03) |
| 6–12 | Pendientes. Adelanto: los tres actuadores (Z, Y, garra) ya probados individualmente por separado |

## Documentos vigentes (leer estos)

| Qué | Archivo |
| --- | --- |
| **Robot:** conexiones finales (fuente de verdad) | `esquematico/CONEXIONES_VERSION_FINAL_2026-10-24.md` (la del 10-23 queda como historial) |
| Robot: verificación del esquemático y pines de firmware | `docs/revision_pcb/VERIFICACION_ESQUEMATICO_FINAL_3_agentes.md` |
| Robot: BOM, serigrafía, ajustes de uso | `docs/revision_pcb/REDISENO_MINIMO_auditoria_5_agentes.md` |
| Robot: reglas de diseño JLC → Altium | `docs/REGLAS_DISENO_JLC_ALTIUM.md` |
| Robot: checklist y diagrama de acomodo | `docs/CHECKLIST_LAYOUT_PCB.md`, `docs/DIAGRAMA_ACOMODO_PCB.jpg` |
| **Guante:** conexiones | `esquematico/GUANTE_conexiones_2026-10-24.md` (**leer las notas del inicio y del final**: el cuerpo del md tiene errores; manda el esquemático de KiCad) |
| Guante: revisión de 5 agentes | `docs/REVISION_PCB_GUANTE_5_agentes_2026-10-24.md` |
| Guante: notas para el firmware | `docs/NOTAS_FIRMWARE_GUANTE.md` |

## Pendientes inmediatos

**Antes de pedir a JLC**
- [x] Robot: punto de serigrafía de C1 junto al pad de GND resuelto (2026-10-31, confirmado por la usuaria).
- [x] Robot: aplicar en el esquemático y el layout los cambios confirmados (P1/P2 pines 3-4, IO15/IO4, etiquetas de red). Tiene que haberse hecho: las placas ya llegaron fabricadas y armadas (2026-11-20), así que el pedido a JLC ya se hizo con estos cambios aplicados. (Corregido 2026-12-01: ya no puede seguir abierto.)
- [x] Guante: DRC final con zonas rellenas: 0 errores, 0 avisos, 0 sin conectar (2026-11-02, captura).
- [x] Robot: Gerbers, BOM y CPL. Igual que arriba: ya se pagó (2026-11-04), se aprobaron vistas previas (2026-11-10) y llegó fabricado (2026-11-20); no pudo faltar esto. (Corregido 2026-12-01.)
- [x] Robot: BOM de JLC con las "Partes elegidas en el pedido de JLC" de más abajo. Mismo razonamiento: ya se pidió y llegó. (Corregido 2026-12-01.)
- [x] Vista previa de ensamblado de JLC: franja de C1, C2 y C3 hacia GND; cátodo de D1 arriba, hacia 12V VM (no hacia J1). Revisado y aprobado 2026-11-04 (ver Historial). (Corregido 2026-12-01: seguía marcado como abierto por error.)
- [x] Guante flexible: **no se reduce**; medida final **71.5 × 176.25 mm** (la usuaria agrandó la placa, confirmado 2026-10-31; con rieles de ensamblado: 81.5 × 186.25 mm). Decisión de la usuaria: al acortar no queda espacio entre los botones del dedo de en medio para que el dedo se doble.
- [x] Guante flexible: refuerzo FR4 de **0.2 mm** (decisión de la usuaria).
- [x] Guante flexible: Gerbers generados (2026-10-31, confirmado por la usuaria).
- [x] Guante flexible: visor de JLC revisado (68 taladros, refuerzo, contorno) (2026-11-02).
- [x] Guante y robot pagados (2026-11-04).
- [x] (2026-11-10: vistas previas de guante y robot aprobadas, en fabricación) Guante flexible: revisar el archivo de producción (carpeta `ok`): refuerzo con 68 aberturas, incluidos SW2–SW4, ventanas de R1/C2/C1, contorno 71.5 × 176.25 mm.
- [x] Guante: C1 470 µF (~Ø8) ya lo tienen (confirmado 2026-11-13).
- [x] Robot: C1 470 µF Ø10×13.5mm ya lo tienen (confirmado 2026-11-13).
- [ ] **Guante: comprar MT3608 (módulo convertidor boost, LiPo → 5.0V).** Único pendiente de compra junto con C2, confirmado 2026-11-20.
- [ ] Guante: comprar C2 (100 nF 0805). Único pendiente de compra junto con el MT3608, confirmado 2026-11-20.
- [x] Robot: bornera J1 (x2) — ya la encontraron (confirmado 2026-11-20); ya no está pendiente de compra.

**Compras / posesión — confirmado por la usuaria (2026-11-16): ya tiene todo lo siguiente**
- [x] Robot: J2 (header hembra 1×6, JGA+encoder).
- [x] Robot: P1, P2 (headers macho 1×4, a los DRV8825).
- [x] Robot: módulos DRV8825 ×2 (U1/U2).
- [ ] **Robot: módulo TB6612FNG/ROB-14450 (U3) — CORRECCIÓN 2026-12-03: no se tiene, lo que se compró de más fue un A4988. Pendiente de compra real.**
- [x] Guante: LiPo 1S (celda).
- [x] Guante: J1 (conector pantalla), J2 (conector MPU), J3 (flex), J4 (batería/switch), J5/J6 (headers ESP32).
- [x] Guante: SW1 (interruptor de encendido).
- [x] Guante: pantalla ST7789 (7 pines, sin CS).
- [x] Guante: sensor flex y MPU6050.
- [x] Guante: SW5 (selector de modo).
- [x] Ambos ESP32 (robot y guante).

**Al armar**
- [x] Módulo de U3 corregido: se cambió el A4988 por un TB6612FNG de repuesto (verificado sin daño, pin 1 alineado con la huella en Altium). Garra probada funcionando (ver Historial 2026-12-03).
- [x] Cable del JGA: carcasa armada por función con el multímetro, GND (pin 2) y VCC (pin 5) verificados por continuidad con todo desenergizado. M1/M2 sin verificar (no crítico).
- [ ] Probar el encoder a 3.3 V.
- [ ] Pares de bobinas de cada 17HS4401 (pines 1-2 y 3-4 de P1/P2, ~1.5 Ω).
- [x] Guante: con el multímetro en continuidad, GND contra los pines 6, 7, 8 y 9 de J5. No debe pitar sin presionar y sí presionando el botón. Hacerlo **antes** de poner la ESP32. (confirmado 2026-11-20: botones funcionan)
- [ ] Guante: confirmar con el multímetro que la pata central de SW1 es la común.
- [ ] Guante: ajustar el MT3608 a **5.0 V antes** de conectarlo a J4. Revisar la polaridad de J4.
- [x] Guante: soldar el MPU6050 de reemplazo en la placa nueva y correr `i2c_scanner_guante.ino` (confirmado 2026-12-01: aparece en 0x68, estable).
- [x] Guante: subir `mouseconadapparagarra.ino` (sketch principal) y probar botones + MPU juntos en la placa nueva (confirmado 2026-12-01: Air Mouse completo funciona — cursor por giroscopio + clics).
- [ ] Robot armado: revisar el RSSI con `pruebareceptora` (≈ −60/−70 dBm y 0 % de pérdida), porque la placa no tiene recorte de cobre bajo la antena.

**Datos por confirmar**
- [ ] Corriente del JGA trabado (a 12 V, fuente limitada, < 1 s).
- [ ] Si el brazo (eje Y) cae desenergizado → ¿hace falta solución mecánica?
- [ ] Guante: que la pantalla sea una ST7789 de 7 pines sin CS.

**Firmware (después)**
- [x] ~~Guante: corregir los pines de los botones~~ Corregido y confirmado funcionando el 2026-11-20.
- [ ] Guante: lectura del flex, pantalla. Ver `docs/NOTAS_FIRMWARE_GUANTE.md`.
- [ ] Robot: pines de la garra `G_AIN1 15`, `G_PWM 4`. El sentido de los motores puede quedar invertido por el cambio de P1/P2: corregir DIR en firmware.
- [ ] Sketch de prueba del motorreductor (abrir / cerrar / detener, PWM ≤ 60 %, tiempo máximo).
- [ ] Sketch de prueba de cada motor paso a paso (jog, comando "fijar cero", límites por software).
- [ ] Selector de modo MOUSE/ROBOT: SW5 (IO26) es candidato.

## Decisiones vigentes: PCB del robot (Altium)

| Tema | Decisión | Fecha |
| --- | --- | --- |
| Motores | U1/P1 = motor Z (base): STEP IO26, DIR IO25, EN IO33. U2/P2 = motor Y (brazo): STEP IO32, DIR IO27 | 2026-10-23 |
| P1/P2 | Pin 3 = A1 (Puerto1), pin 4 = A2 (Puerto2), para evitar un cruce de pistas | 2026-10-24 |
| Garra | AIN1 = **IO15**, AIN2 = IO2, PWMA = **IO4** (intercambiados para el ruteo; arranca en freno) | 2026-10-24 |
| Drivers | DRV8825 para Z e Y. ROB-14450 (TB6612) para la garra | 2026-10-22 |
| Despertar drivers | RST + SLP de U1/U2 → 3.3V | 2026-10-23 |
| EN motor Z | IO33 con R2 10 kΩ a 3.3V → arranca apagado hasta que el firmware lo arme | 2026-10-23 |
| EN motor Y | Sin conectar → siempre habilitado, sostiene el brazo | 2026-10-23 |
| Micropasos | M2 a 3.3V, M0/M1 sin conectar → 1/16 de paso, 3200 pasos/vuelta | 2026-10-23 |
| Alimentación de la ESP32 | Por USB desde la laptop. Sin regulador | 2026-10-23 |
| Orden de encendido | Encender: USB → 12 V. Apagar: 12 V primero, USB después | 2026-10-23 |
| Fusible / finales de carrera | No se ponen. Fuente con límite de corriente; cero por comando | 2026-10-23 |
| Encoder del JGA | IO34/IO35 con R3/R4 10 kΩ a 3.3V; alimentado a 3.3V desde J2 | 2026-10-23 |
| J2 | Header hembra 1×6: 1 M2, 2 GND, 3 B (IO35), 4 A (IO34), 5 3.3V, 6 M1 | 2026-10-23 |
| Desacoplo (designadores del Altium) | U1: C2 100 µF + C4 100 nF. U2: C3 100 µF + C5 100 nF. C1 470 µF a la entrada | 2026-10-24 |
| Anchos de pista | 12 V/GND 2 mm (clase Potencia), motores 1 mm (clase Motor), 3.3V 0.5, señales 0.3 | 2026-10-24 |
| Antena | USB al borde. **Sin recorte de cobre** (decisión de la usuaria). Verificar el RSSI al armar | 2026-10-24 |
| Agujeros de montaje | No se ponen | 2026-10-24 |
| Serigrafía | J1 y J2 con nombres; P1/P2 sin etiqueta | 2026-10-24 |
| Partes de JLC | En Altium se quedan los componentes del Vault; los códigos LCSC se asignan al subir el BOM | 2026-10-24 |

**Partes elegidas en el pedido de JLC (2026-10-25, robot, PCBA Economic, 2 placas):**
- C1 = C2162891 (Nichicon UCL1V471MNL1GS, el original, Ø10 × 13.5).
- C2/C3 = C3646856 (JARSON XT1V101M0810, 100 µF 35 V Ø8).
- C4/C5 = **C28233** (Basic, 100 nF 0805 100 V). Reemplaza a C77082 para bajar el cargo Extended.
- D1 = C552915 (Nexperia PMEG4050ETP, SOD-128 40 V 5 A; la huella de D1 es SOD-128).
- R1–R4 = C17414.
- Sin colocar: J1, J2, P1, P2, U0–U3.

**Componentes (catálogo JLC, referencia anterior):**
- C1 470 µF 35 V = C305383 (VT1V471M-CRG10, Ø10).
- C2/C3 100 µF = **C569485** (SUNCON 50CE100LX+P, 50 V, Ø8 × 10.2; alternativa C3646856).
- C4/C5 100 nF 0805 = C49678 (YAGEO CC0805KRX7R9BB104).
- R1–R4 10 kΩ 0805 = C17414.
- D1 SS54.
- Módulos, J1, J2, P1, P2 y headers hembra se sueldan a mano.

## Decisiones vigentes: PCB del guante (KiCad)

| Tema | Decisión | Fecha |
| --- | --- | --- |
| ESP32 | DOIT ESP32 DevKit V1 de 30 pines en J5/J6 (orientación confirmada contra la placa física) | 2026-10-24 |
| Pines | FLEX IO34; botones IZQ IO32, DER IO33, RUEDA IO25; SW5 IO26; pantalla SCK 18, SDA 5, RES 17, DC 16; MPU SDA 21, SCL 22 | 2026-10-24 |
| Sensor flex | J3: 3.3V → flex → FLEX; R1 **47 kΩ** de FLEX a GND; C2 **100 nF 0805** de FLEX a GND. Revisado por 3 agentes: funciona | 2026-10-24 |
| Alimentación | **LiPo 1S → TP4056 con protección → MT3608 a 5.0 V → J4 (1 = +, 2 = GND) → SW1 → VIN**. Los módulos van por fuera; la placa no cambia | 2026-10-24 |
| SW1 | Huella con pads en orden 3–1–2: **pin 1 (centro, común) → VIN**, pin 3 → J4 pin 1, pin 2 sin conectar | 2026-10-24 |
| Botones | La huella corresponde a los botones que tiene la usuaria | 2026-10-24 |
| Pistas | 0.4 mm en todo el guante (aguanta ~1 A; consumo pico ~0.5 A) | 2026-10-24 |
| Antena | Sin recorte de cobre (decisión de la usuaria) | 2026-10-24 |
| Fabricación | JLCPCB, componentes soldados a mano | 2026-10-24 |
| **Placa flexible (opción B)** | La usuaria elige hacer el guante **flexible (FPC) con refuerzos FR4**: palma rígida, dedos flexibles. JLC no hace rigid-flex. Plan: copia del proyecto; refuerzo FR4 (ahora 0.2 mm) en **TOP** (lado de componentes, porque son THT) dibujado en User.1, con ventanas para R1, C2 y C1; un refuerzo por botón; relleno GND cuadriculado; sin vías en las zonas de doblez; teardrops; esquinas redondeadas. Pedido: 2 capas de 0.12 mm, cobre 1/2 oz, PI sin adhesivo si se ofrece, coverlay amarillo, ENIG | 2026-10-25 |

**Pedido del guante flexible (2026-10-25, opciones reales de la página de JLC Flex):**
- **Refuerzos ya dibujados en User.1:** polígono de la palma que cubre todas las piezas THT, con ventanas solo para R1, C2 y C1 (C1 a más de 1 mm de J6); borde superior unos 2 mm bajo la base de los dedos; un rectángulo por botón (SW2, SW3, SW4), libre entre ellos. Van en TOP y se suelda por abajo.
- **Cobre y contorno ya hechos:** relleno GND cuadriculado, teardrops, Fillet de 1 mm en las esquinas internas, sin vías en los dedos.
- **Página de JLC:** substrate 25 µm, 2 capas, 71.5 × 176.25 mm (81.5 × 186.25 con rieles), Qty 5, coverlay amarillo, Electro-deposited, ENIG 1U", cobre 0.5 oz, coverlay PI 12.5/AD 15, EDA Other, Stiffener FR4, Lift tab No, EMI Without, Laser, Confirm Production file **Yes**, Remove Mark, Flying probe, Silkscreen on stiffener No.
- **Grosor FR4: 0.2 mm** (decisión de la usuaria). Claude había recomendado 0.4–0.6 mm porque 0.2 mm deja la palma menos rígida; al armar, no doblarla con las piezas soldadas.
- **Remark anterior (no cabe, límite de 200 caracteres):** "FR4 stiffener 0.2 mm on TOP side (component side). Stiffener layer: Gerber file fr4t_0.2. The 68 openings drawn in this layer for through-hole parts are intentional and align with the PTH holes. Windows in the stiffener for SMD parts R1, C2, C1. Please contact me before production if anything needs to change."
- **Remark vigente (2026-11-02, 168 caracteres):** "FR4 stiffener TOP: Gerber fr4t_0.2. Its 68 round openings align with PTH holes, intentional. Windows for SMD R1, C2, C1. Contact me before production if changes needed."
- **2026-11-02:** agujeros dibujados en User.1; revisada una captura parcial en KiCad, lo visible se ve correcto. Después, en capturas del visor de JLC con zoom, se comprobó que el ZIP trae las aberturas en J5, J6 y SW2–SW4, y los taladros suman 68 (3 + 49 + 16). La usuaria confirma que puso el Remark y que las opciones del pedido coinciden. Sigue revisar el archivo de producción antes de aprobarlo.
- **2026-11-02, revisión con 5 agentes (solo capturas y documentos; los Gerbers no están en esta laptop):** los 5 dan "lista con reservas", sin defecto demostrado. Se retira el "listo para pagar" hasta comprobar: diámetro real de las aberturas (en capturas parecen ~2.1/2.45/2.8–3.0 mm, no 1.1/1.3/1.6; puede ser efecto visual), ventana de C1 (toca o corta el pad 1, ampliar ~1 mm), DRC con zonas rellenas, nombre y fecha de `fr4t_0.2` en el ZIP, ancho real entre filas del DevKit y medidas de botones, pines del módulo de pantalla. Al armar: Kapton en esquinas de los dedos y bordes del refuerzo, sin doblar a 2–3 mm de esos bordes; identificar polaridades con multímetro, porque la serigrafía puede quedar cubierta.
- **2026-11-02, causa de las aberturas grandes:** la usuaria capturó 1.1/1.3/1.6 como radio, no como diámetro (diámetros reales 2.2/2.6/3.2 mm; en J1–J6 se juntan, paso 2.54). Hay que rehacerlas con radio 0.55/0.65/0.80 mm, volver a generar el ZIP y subirlo. La usuaria indica que lo demás de la revisión está bien.
- **2026-11-02, segunda revisión con 5 agentes (captura de KiCad de las 20:40):** las aberturas ya miden ~1.0/1.23/1.5 mm, con ~1.3 mm de FR4 entre pines. Las ventanas de R1, C2 y C1 tienen 0.35–0.54 mm de holgura, sin pads tapados; C1 ganó ~0.9 mm. Veredicto: **aún no pagar**, por falta de evidencia, no por defectos. Faltan: la barra de estado de KiCad (Pads 74, Vías 0, Segmentos 68, Redes 35, Sin enrutar 0), el DRC con zonas rellenas, el ZIP nuevo con Re-Upload, el visor con zoom (J1–J6, dedos y C1 completa) y revisar las opciones del pedido después del Re-Upload. La huella de C1 parece de Ø8 (pads a ~7.4 mm, courtyard ~9 mm). Como es sin ensamblado, comprar un C1 de 470 µF que coincida con esa huella, no el de Ø10 de la línea 99.
- **2026-11-02, 20:48:** la barra de estado de KiCad coincide (Pads 74, Vías 0, Segmentos 68, Redes 35, Sin enrutar 0), así que no se tocó el cobre. El visor muestra el ZIP nuevo (ya no salen los anillos grandes). La usuaria confirma que el DRC, el chequeo del refuerzo en el visor y las opciones del pedido coinciden, aunque eso no tiene captura. **Guante listo para pagar.** Sigue revisar el archivo de producción el mismo día en que llegue y comprar un C1 que coincida con la huella (~Ø8).
- **2026-11-02, tercera revisión con 5 agentes:** veredicto **pagar**: 2 sin reservas y 3 con reservas, ninguno con bloqueantes. Reservas: no hay captura de User.1 en los dedos (SW3/SW4) después de la corrección; guardar KiCad, cuyo título tenía "*"; al llegar el archivo de producción, descargar la carpeta `ok` y comprobar la capa fr4t_0.2, las 68 aberturas, las ventanas, los 68 PTH, el contorno de 71.5 × 176.25 mm y que el cobre no cambió. Revisar también el resumen del pedido después de pagar (0.12 mm, 0.5 oz, FR4 0.2, sin ensamblado, Remark), porque esas opciones no aparecen en el archivo de producción.
- **2026-11-02, 20:53, capturas finales:** DRC con zonas rellenas: 0 errores, 0 avisos, 0 sin conectar. Visor con el refuerzo: aberturas en todos los pines de la palma y ventanas de R1, C2 y C1 abiertas. Pedido verificado: 0.12 mm, 0.5 oz, ENIG 1U", PI 12.5/AD 15, FR4 0.2, Lift Tab No, Confirm Production file Yes, Silkscreen on Stiffener No, Remark de 168/200 caracteres. Copper Type queda en Electro-deposited porque Rolled Annealed no está disponible con esta configuración. Sin captura: capas, cantidad, medidas y PCB Assembly.
- **2026-11-02, cuarta revisión con 5 agentes:** veredicto **pagar**: 2 sin reservas y 3 con reservas, ninguno con bloqueantes. Corrección: en la captura 20.52.56 lo negro es la forma de los pads (quedaron capas encendidas), así que esa vista no comprueba las aberturas. Estas quedan comprobadas solo en KiCad (20.40.01); en el archivo de producción hay que comprobarlas, junto con SW3/SW4. Antes de pagar: revisar en la página Flex, 2 capas, Qty 5, 71.5 × 176.25 mm y PCB Assembly apagado, y guardar KiCad. Opcional: ver cuáles son las 5 pruebas ignoradas del DRC.
- **Tamaño:** se queda en 71.5 × 176.25 mm. **Ideas descartadas para reducir:** dedos de 5–6 cm con botones a media altura; subir la ESP32 hacia la fila J1/J2/J3/SW5 (palma de ~90 a ~70 mm); girar J2 a vertical (ancho de 80 a ~65 mm). Alternativa barata: opción C, palma rígida + botones con cables, ~$5.

**Ensamblado del guante flexible (2026-10-31):** la usuaria **mantiene el ensamblado de JLC** para que suelden algunas piezas. Economic aparece bloqueado: solo Standard. Falta definir qué piezas, y subir BOM y CPL. Por confirmar con JLC: si pueden imprimir pasta y colocar R1, C2 y C1 dentro de las ventanas del refuerzo de TOP. Stiffener = FR4 con EDA Other sí se fabrica, con revisión manual.

**Revisión del pedido flexible por 3 agentes (2026-10-31):** no pagar todavía. Falta: origen del tono naranja en el visor; User.1 dentro del ZIP como `fr4t_0.2.gbr`; **conservar** el mapa de taladros (la propuesta de quitarlo era incorrecta) y comprobar los 68 taladros; respuesta escrita de JLC sobre orden de refuerzo y ensamblado, SMD en ventanas, taladros en el FR4 sólido y marcas tapadas; 0.12 mm con 0.5 oz; Confirm Production file = Yes; DRC con zonas rellenas; piezas a ensamblar, BOM y CPL. El Remark de esta revisión ya fue reemplazado por el "Remark vigente" de arriba.

**Refuerzo en KiCad (revisado 2026-10-31):** R1, C2 y C1 ya tienen ventana (C1 corregida el mismo día y abierta hacia el borde del refuerzo). User.1 es sólido en los pines THT: los cuadros negros del visor no eran aberturas del refuerzo, así que hay que confirmar con JLC si taladran los 68 PTH desde el archivo de taladros o si hay que dibujar los agujeros.

**Alternativa sin esperar a JLC (4 agentes, 2026-10-31):** los 4 descartan pedir con el refuerzo sólido. Plan: restar 68 agujeros de User.1 (taladro + 0.3 mm; holgura de un fabricante, no regla de JLC), Confirm Production file = Yes y Remark actualizado. Falta decisión de la usuaria: con ensamblado (opción B, cargos de flex desde ~$87.61 según la tarifa publicada, antes de piezas y juntas y sin cupón; ampliar ventanas) o sin él (opción C, soldar R1, C2 y C1 a mano). Espera sugerida a soporte: hasta el 2026-11-01 22:00, Puebla. Robot: se sugiere pagarlo por separado, sin esperar al guante.

**Respuesta de soporte de JLC (recibida por la usuaria, registrada 2026-11-02):** con EDA Other el sistema puede no reconocer `fr4t_0.2`: indicar archivo y requisitos en el Remark. **No asumir que el archivo de taladros se aplica al refuerzo.** No confirman el orden de pegado ni el ensamblado en ventanas; la revisión completa es **después de pagar**, sin garantía de aprobación, y los ingenieros contactan si hace falta cambiar algo. Silkscreen on Stiffener = No: la serigrafía bajo el refuerzo puede quedar cubierta. **Consecuencia:** dibujar los 68 agujeros deja de ser opcional. Sigue pendiente la decisión con o sin ensamblado.

**Decisión final del guante (2026-11-02):** **sin ensamblado de JLC** (decisión de la usuaria; reemplaza a "mantiene el ensamblado" del 2026-10-31). PCB Assembly apagado, medidas 71.5 × 176.25 mm, sin BOM ni CPL. R1, C2 y C1 se sueldan a mano; las ventanas se conservan. Falta: restar los 68 agujeros de User.1, regenerar, revisar el visor y pagar.

**Uso:** SW1 en apagado al conectar la ESP32 por USB a la computadora. SW1 no desconecta el TP4056 ni el MT3608 de la LiPo, así que hay que desconectar la batería si se va a guardar.

## Comportamiento de la placa del robot (para el firmware)

- Pines: `Z_STEP 26`, `Z_DIR 25`, `Z_EN 33` (activo en bajo), `Y_STEP 32`, `Y_DIR 27`, `G_AIN1 15`, `G_AIN2 2`, `G_PWM 4`, `ENC_A 34`, `ENC_B 35`.
- Z arranca deshabilitado; Y siempre energizado (sostiene mientras haya 12 V y USB).
- 1/16 de paso: 3200 pasos/vuelta; AccelStepper con `setMinPulseWidth(3)` y rampas.
- La garra arranca en STOP y STBY está fijo en alto. Se detiene con AIN1 = AIN2 = LOW. PWM ≤ 60 % al cerrar, con tiempo máximo.
- Sobrecorriente en un DRV8825 → queda bloqueado hasta quitar los 12 V; en Y suelta el brazo.
- Arduino-ESP32 3.x:
  - EN sin glitch: `pinMode(INPUT)` → `digitalWrite(HIGH)` → `pinMode(OUTPUT)`;
  - AIN en bajo antes de `ledcAttach`;
  - watchdog;
  - nunca armar automáticamente;
  - tras un reset la posición es desconocida → comando de cero.

## Estado del guante (histórico: prototipo fresado, ya superado por la PCB armada — ver Historial 2026-11-20 para el estado vigente)

- Fallas (2026-10-22): el GPIO 25 lee presionado siempre y el MPU6050 da lecturas en cero o congeladas. En la PCB, el GPIO 25 es SW4 (RUEDA). La causa más probable es un corto o puente de soldadura. La placa de JLC con máscara lo debería evitar; hacer la prueba de continuidad al armar.
- ~~El sketch tiene los botones en 25/32/33; según la PCB deben ser IZQ 32, DER 33, RUEDA 25.~~ **Corregido y confirmado funcionando el 2026-11-20** en la PCB armada.
- **Sketch actual (verificado contra el código el 2026-12-01): `ENVIAR_CLICS = true`** (ya no es `false`; el dato anterior estaba desactualizado). Los clics del mouse están habilitados, no solo el movimiento del cursor. Pendiente: confirmar si sigue el problema de que el cursor se movía más lento al agregar ESP-NOW.

## Historial

### 2026-12-06 (proyecto dado por terminado por la usuaria)
- **La usuaria decide cerrar el proyecto aquí** (entrega ya pasada). Queda como registro final de estado para quien retome esto después.
- **Lo que sí quedó funcionando y probado end-to-end** (sesión 2026-12-03): Air Mouse completo (cursor por giroscopio + clics por Bluetooth), ESP-NOW entre guante y robot, selector de modo SW5 (alternador por software, Modo 1 Mouse / Modo 2 Robot), y en Modo 2 el guante controlando los 3 actuadores (MED cicla Z→Y→Garra, IZQ/DER mueven el actuador seleccionado). Motor Y y la garra (JGA25-370 + TB6612FNG) confirmados moviéndose bien por el guante. Sensor flex confirmado leyendo correctamente (aunque no integrado al control).
- **Lo que quedó sin resolver:**
  - **Motor Z (base, DRV8825 U1/P1): nunca se logró que girara.** Diagnóstico extenso (ver entradas del 2026-12-03 abajo) descartó corriente, VREF, bobinas en corto y obstrucción mecánica; la falla parecía seguir a la posición/conexión de Z incluso probando dos motores distintos (17HS4401 original y un 17HS2408 de repuesto), lo que apuntaba a una conexión floja en el módulo U1 o el conector P1 — se pidió reasentarlos pero no se llegó a confirmar si eso lo resolvió. **Nota:** no se confirmó si el motor quedó físicamente desconectado del robot entre sesiones ni si se llegó a subir algún código distinto para el motor Z; el código de `control_robot_esp_now.ino` en el repo sigue intacto, tal como quedó el 2026-12-03.
  - **Pantalla ST7789 del guante: sin encender.** Código escrito (SPI por software, SCK18/MOSI5/RES17/DC16, sin CS) pero la luz de fondo (BLK, fija a 3.3V por hardware) nunca prendió — apunta a alimentación o soldadura en J1, no al código. Sin diagnosticar a fondo.
  - **Último problema reportado (2026-12-04), sin resolver:** el guante dejó de responder — ni Bluetooth conectaba ni la garra respondía por ESP-NOW — y además no se pudo volver a subir el sketch (error de conexión USB/bootloader: "Failed to connect to ESP32 ... serial TX path seems to be down"). No se confirmó si el guante seguía corriendo el firmware anterior (no se llegó a revisar el Monitor Serie sin intentar subir) ni la causa de fondo. **Posibles puntos de partida para quien retome:** revisar alimentación/batería del guante, probar con otro cable/puerto USB, y revisar si algo se desconectó físicamente en el guante al trabajar en el motor Z del robot (son placas separadas, pero vale la pena descartarlo).
- **Todo el código, documentación e historial quedan sincronizados en GitHub** (`https://github.com/anapaumen/Produccion_electronica`, commit `b1b94ab` en adelante hasta este cierre) — nada quedó solo en local. Cualquier sesión futura puede retomar desde aquí leyendo este archivo y `CONTEXTO_RAPIDO.md`.

### 2026-12-03 (pausa de sesión — switch confirmado, flex confirmado, pantalla y motor Z pendientes)
- **SW5 (selector de modo) confirmado funcionando**: resultó ser un switch **momentáneo** (da LOW solo mientras se presiona), no de palanca fija como se asumió al inicio. Se cambió el código de `mouseconadapparagarra.ino` para usarlo como **alternador por software** (un toque cambia de modo y se queda así; debounce de 300 ms). Modo 1 = Air Mouse normal. Modo 2 = control del robot: **MED cicla el actuador seleccionado (Z→Y→Garra→Z...)**, IZQ/DER son acción negativa/positiva — se restauró este comportamiento (la primera versión solo dejaba controlar la garra en modo 2, pero la usuaria pidió que modo 2 controle los 3 actuadores como antes). En modo 1 no se manda nada por ESP-NOW al robot.
- **Pantalla ST7789 (J1): código agregado pero sin probar con éxito** — se agregó a `mouseconadapparagarra.ino` usando SPI por software (SCK 18, MOSI/SDA 5, RES 17, DC 16, CS=-1, resolución asumida 240×240) para mostrar "MOUSE"/"GARRA" según el modo. **Al subir, la pantalla no prende ni la luz de fondo (BLK, fija a 3.3V por hardware, no por código)** → esto apunta a un problema de alimentación/soldadura en J1 (VCC, GND o BLK), no de código. **Pendiente:** medir con el guante encendido (USB) el voltaje en J1 entre pin 2 (VCC) y pin 1 (GND), y entre pin 7 (BLK) y GND; si da 0V en alguno, hay una conexión floja o soldadura fría ahí. Se decidió pausar esto y no bloquear la demo por la pantalla (no es necesaria para la entrega).
- **Sensor flex confirmado funcionando**: se creó `firmware/prueba_flex_guante/prueba_flex_guante.ino` (lee IO34 por ADC, imprime cada 200 ms). Con el sensor en reposo el valor es estable (~2065-2160, ~1.7V); al doblarlo sube hasta ~3427 (~2.76V), un salto real de ~1.1V. Hay bastante ruido montado encima de la señal (sin el capacitor C2 de 100 nF, aún no comprado) pero el cambio recto-vs-doblado es claro. No se usará en la demo de hoy (decisión de alcance, ver abajo); queda confirmado para una sesión futura.
- **Alcance recortado por falta de tiempo (decisión de la usuaria):** el sensor flex y la pantalla quedan fuera de la entrega de hoy; el guante (Air Mouse + botones por ESP-NOW + selector de modo) se considera suficiente.
- **Motor Z: sigue sin resolver.** Último estado: se le pidió a la usuaria reasentar firmemente el módulo U1 (DRV8825) y el conector P1 con todo apagado, por sospecha de conexión floja (dos motores distintos —el 17HS4401 original y un 17HS2408 de repuesto— fallan igual en esa posición: se tensan pero no giran). **Falta el resultado de esa prueba** — es el pendiente más crítico para la demo final. Importante: si los cables de los motores quedaron cruzados entre P1/P2 de las pruebas de diagnóstico anteriores, regresarlos a su posición física original antes de seguir probando.
- **Siguiente sesión, en este orden:** 1) reasentar U1/P1 y volver a probar Z (por teclado primero, luego por guante); 2) si Z funciona, hacer la prueba end-to-end completa de los 3 actuadores por el guante; 3) si sobra tiempo, revisar la alimentación de la pantalla (J1) y retomar flex/pantalla.
- Todo el código de esta sesión está sincronizado y subido a GitHub (commits hasta `46e5146`); nada quedó solo en local.

### 2026-12-03 (demo ESP-NOW probada: garra+Y+selector OK, motor Z con falla; switch de modo agregado)
- **Prueba end-to-end confirmada por la usuaria:** con `control_robot_esp_now.ino` en el robot y el `mouseconadapparagarra.ino` actualizado en el guante, los botones del guante mueven la garra, cambian de actuador (MED) y mueven el motor Y correctamente por ESP-NOW. **El motor Z recibe la señal (vibra) pero no gira.**
- **Diagnóstico del motor Z (en curso, no resuelto):**
  - Límite de corriente de la fuente subido de 0.3 A a 1 A: sin cambio (no era la causa; el VREF del DRV8825, no el límite de la fuente, regula la corriente real al motor).
  - Falla en ambos sentidos de giro → se descarta obstrucción mecánica de un solo lado.
  - VREF de U1 medido en 0.263 V, prácticamente igual al de referencia (~0.257 V) → sin desvío.
  - Continuidad de las bobinas del 17HS4401 original: ~3 Ω cada par (1-2 y 3-4) por separado, sin corto entre fases → bobinas sanas.
  - **Prueba de intercambio de motores entre P1 y P2 (módulos U1/U2 sin mover):** la falla se fue con el motor, no con el driver ni la placa — el motor originalmente en Z, movido a la posición de Y, sigue sin girar; el motor originalmente en Y, movido a la posición de Z, gira bien. Esto apuntaba a que el motor 17HS4401 original estaba dañado físicamente.
  - **Se probó un motor de repuesto 17HS2408** (NEMA17, corriente nominal 0.6 A — investigado por Claude vía web, ver fuentes: datasheetcafe.com/17hs2408-datasheet-stepper-motor, digitalzakka.com; el límite de corriente ya puesto, ~0.5 A, es seguro para este motor sin reajustar VREF). **Resultado: el motor nuevo hace lo mismo** — se tensa al recibir el comando y se destensa sin girar, intermitente (de varios intentos, giró bien 2 veces).
  - **Conclusión actual:** como dos motores distintos fallan igual en la misma posición/conexión, ya no parece ser el motor — se sospecha una conexión floja en el circuito de Z (posiblemente el módulo U1 no completamente asentado en su socket, movido al manipular U3 al lado hoy mismo, o el conector P1). **Se pidió a la usuaria reasentar firmemente U1 y P1 con todo apagado y repetir la prueba varias veces seguidas; pendiente su resultado.**
  - Importante para la próxima sesión: si los cables de los motores quedaron intercambiados entre P1/P2 para las pruebas de diagnóstico, regresarlos a su posición original (motor de la base → P1/Z, motor del brazo → P2/Y) antes de dar por bueno cualquier resultado, porque mientras estén cruzados los comandos "Z"/"Y" no corresponden a los ejes físicos reales.
- **Alcance recortado por falta de tiempo (decisión de la usuaria):** no se va a implementar el sensor flex ni la pantalla del guante para esta entrega; el guante tal como está (Air Mouse + botones por ESP-NOW) se considera suficiente para la demo. Esas dos funciones quedan pendientes para después.
- **Garra: tiempo máximo de movimiento reducido de 1.5 s a 0.4 s** (`G_MAX_RUN_MS` en `control_robot_esp_now.ino`, también copiado a `prueba_motor_garra.ino` si aplica) porque el mecanismo de la garra no tiene recorrido para 1.5 s continuos; se repite el botón si se necesita más recorrido.
- **Switch de modo (SW5, IO26) implementado en `mouseconadapparagarra.ino`:** Modo 1 (reposo/HIGH, pull-up interno) = Air Mouse normal, sin mandar nada al robot. Modo 2 (LOW) = los botones controlan **solo la garra** (IZQ=cerrar, DER=abrir, MED=detener), sin mover el mouse ni ciclar entre Z/Y/Garra. **Supuesto de cableado sin confirmar:** reposo=HIGH=modo 1; si queda invertido, avisar para cambiar la comparación en el código.
  - Esto simplificó también `control_robot_esp_now.ino`: `procesarComandoGuante` ya no cicla por `actuadorSeleccionado` (se quitó esa variable), ahora interpreta directo IZQ/DER/MED del guante como comandos de garra únicamente. El control por teclado (1-6, 0) sigue igual, sin cambios, para poder seguir probando Z/Y manualmente.
  - **Pendiente crítico: este cambio de modo y la simplificación del robot no se han probado todavía** — falta subir ambos sketches actualizados y confirmar que el modo 1 sigue funcionando como mouse y que el modo 2 controla la garra sin disparar Z/Y.

### 2026-12-03 (guante controla el robot por ESP-NOW — sin probar todavía)
- Objetivo: demo en vivo del guante controlando los 3 actuadores de forma inalámbrica (ESP-NOW), para entrega en pocas horas.
- **Cambio en `mouseconadapparagarra.ino`** (guante, también copiado a `firmware/`): se agregó una estructura `ComandoRobot` (secuencia + botón) que se manda por ESP-NOW cada vez que se presiona un botón (flanco de bajada), además del mensaje de texto de diagnóstico que ya existía (no se tocó nada de BLE/MPU/mouse). `boton`: 1=IZQ, 2=DER, 3=MED.
- **Nuevo `firmware/control_robot_esp_now/control_robot_esp_now.ino`** (robot, y copia en `Documents\Arduino\`): combina la recepción ESP-NOW de `pruebareceptora.ino` con la lógica ya probada de mover Z, Y y la garra (de `control_tres_actuadores.ino`). Control desde el guante: **MED** cambia el actuador seleccionado (Z→Y→Garra→Z...), **IZQ**=acción negativa (atrás/cerrar), **DER**=acción positiva (adelante/abrir). También acepta los mismos comandos por teclado (1-6, 0) que `control_tres_actuadores.ino`, para poder probar sin el guante.
- **Pendiente crítico: nada de esto se ha probado todavía.** Falta: 1) subir `control_robot_esp_now.ino` al robot y confirmar por teclado que el movimiento sigue bien (sin romper nada al fusionar los sketches); 2) subir el `mouseconadapparagarra.ino` actualizado al guante; 3) probar end-to-end con ambas placas encendidas (USB primero, luego 12V en el robot) y confirmar que los botones del guante mueven el actuador correcto.
- Nota: los botones del guante ahora también disparan movimiento del robot (no solo clics de mouse) en cuanto el robot esté encendido y en rango — no se implementó un interruptor de modo (SW5) por falta de tiempo; mantener el robot apagado si se usa el guante solo como mouse.

### 2026-12-03 (sketch combinado de los 3 actuadores)
- Se crea `firmware/control_tres_actuadores/control_tres_actuadores.ino` (y copia en `Documents\Arduino\control_tres_actuadores\`): junta la lógica ya probada de `prueba_motor_z_p1.ino`, `prueba_motor_y_p2.ino` y `prueba_motor_garra.ino` en un solo sketch, sin cambiar pines ni lógica de seguridad. Comandos por Monitor Serie: `1`/`2` Z adelante/atrás, `3`/`4` Y adelante/atrás, `5`/`6` garra abrir/cerrar, `0` detener garra. Advertencia en el propio sketch: mover un actuador a la vez, porque los pasos de Z/Y son bloqueantes (~1.6 s) y pueden retrasar el tope de 1.5 s de la garra si se traslapan comandos.

### 2026-12-03 (garra funcionando — TB6612FNG en U3)
- Resuelto el hallazgo de abajo: la usuaria tenía un TB6612FNG de repuesto (y un L298N como respaldo). Revisado sin daño visible ni corto (VM-GND y VCC-GND sin continuidad), orientación del pin 1 verificada contra la huella de U3 en Altium (`altium_robot/`, abierto en Altium Designer Viewer), y colocado en el socket de U3 en lugar del A4988.
- Prueba con fuente **Keithley 2231A-30-3** (no la GW Instek usada con Z/Y): CH1 a 12V con límite de corriente 0.3 A, configurado por teclado (V-Set/I-Set), sin necesidad de cortocircuitar nada (a diferencia de la GW Instek). Orden de encendido: USB primero, 12V después.
- **Se subió `prueba_motor_garra.ino` y la garra se movió correctamente con `a` (abrir) y `c` (cerrar), con `s` (detener) funcionando; corriente y temperatura normales, sin dispararse ni calentar.**
- Con esto, **los tres actuadores del robot (Z, Y, garra) quedan probados individualmente por primera vez.** Pendiente: firmware integrado (jog, límites por software, comando de cero) y verificar M1/M2 del JGA (no crítico, solo definiría qué comando es "abrir" físicamente).

### 2026-12-03 (hallazgo crítico: módulo equivocado en U3)
- **Antes de energizar la garra, se encontró que U3 tiene un A4988 (driver de paso a paso) en vez del TB6612FNG/ROB-14450** que requiere el motorreductor DC del JGA. Confirmado con foto: U1 y U2 sí tienen sus DRV8825 correctos; solo U3 está mal. El A4988 se controla por STEP/DIR para dos bobinas de stepper, incompatible con el esquema AIN1/AIN2/PWM que necesita el JGA — **no se puede energizar así**, riesgo de dañar el módulo, el motor o la ESP32.
- **Corrección a la entrada del 2026-11-16:** ahí se dio por confirmado que ya se tenía el TB6612/ROB-14450 junto con los DRV8825 ×2. **Era un error: la usuaria confirma el 2026-12-03 que no lo tiene — lo que compró de más fue un A4988.** El módulo TB6612FNG/ROB-14450 para U3 sigue pendiente de compra.
- **Pendiente crítico:** comprar el módulo (idealmente el ROB-14450 exacto, que encaja directo en el socket de U3; si no se consigue, cualquier módulo con chip TB6612FNG sirve cableado con jumpers al socket de U3 usando el pinout de `CONEXIONES_VERSION_FINAL_2026-10-24.md` sección U3: pin1 VM, pin2 VCC, pin3/8/9 GND, pin4 AO1→J2 pin6/M1, pin5 AO2→J2 pin1/M2, pin13 STBY, pin14 AI1/IO15, pin15 AI2/IO2, pin16 PWMA/IO4). Mientras tanto, **dejar el socket de U3 vacío** (sin el A4988) para evitar energizarlo por error. El sketch `prueba_motor_garra.ino` queda listo pero sin probar hasta tener el módulo correcto.

### 2026-12-03
- **Encoder del JGA confirmado funcionando**: con `prueba_encoder_garra.ino`, A y B alternan entre 0 y 1 al girar el eje a mano, pulsos subiendo en ambos canales. Una corrupción puntual del Monitor Serie (caracteres basura) se debió a mover el cable USB con una pinza mientras se giraba el eje; al repetir la prueba sin mover el cable no volvió a pasar — no es un problema de hardware.
- M1/M2 del motorreductor **no se verificaron por continuidad** (se decidió no detenerse en eso por tiempo: si quedan invertidos solo cambia el sentido de giro, se corrige en firmware o cambiando el cableado, sin riesgo).
- Se crea `firmware/prueba_motor_garra/prueba_motor_garra.ino` (y copia en `Documents\Arduino\prueba_motor_garra\`): control de U3 (TB6612/ROB-14450) por AIN1=IO15, AIN2=IO2, PWM=IO4; comandos por Monitor Serie `a`=abrir, `c`=cerrar, `s`=detener; PWM limitado a 60% (153/255) y tiempo máximo de 1.5 s por movimiento (se detiene solo). STBY de U3 fijo en alto por hardware, no se controla desde el sketch. **Pendiente: aún no se ha energizado ni probado** — falta repetir el protocolo de seguridad de Z/Y (fuente en bajo amperaje, un solo actuador a la vez) antes de dar el primer comando de movimiento.

### 2026-12-02 (sketch de diagnóstico del encoder)
- **Cable del JGA armado y verificado**: GND confirmado por continuidad (pin 2 de la carcasa nueva contra un GND conocido de la placa) y sin corto entre VCC y GND. M1/M2 y A/B quedan pendientes de verificar (no críticos: si quedan invertidos solo cambia el sentido de giro o de conteo, corregible en firmware).
- Se crea `firmware/prueba_encoder_garra/prueba_encoder_garra.ino` (y copia en `Documents\Arduino\prueba_encoder_garra\`): lee A (IO34) y B (IO35) como `INPUT` (sin pull-up interno, la placa ya trae R3/R4 a 3.3V) y reporta cada cambio y un contador de pulsos por Monitor Serie (115200 baud). Pendiente: la usuaria lo compila/sube desde Arduino IDE, alimenta la placa solo con USB (sin 12V) y gira el eje del motorreductor a mano para confirmar que A y B alternan.

### 2026-12-02 (identificación del cable del JGA para J2)
- Al armar el cable del JGA (motor con encoder, conector de fábrica hacia el motor con hilos sueltos del lado de J2 — datasheet: 1 M1, 2 GND, 3 C1/A, 4 C2/B, 5 VCC, 6 M2; coincide con la serigrafía de J2 en la PCB: 1 M2, 2 GND, 3 B, 4 A, 5 3V3, 6 M1, sin inconsistencias), al medir continuidad con el cable puesto en J2 y en el motor **se detectó un pitido franco de continuidad entre A, B y GND**. Causa real: **la ESP32 estaba energizada por USB durante la medición** (no estaba desenergizada la placa); al desconectar el USB la continuidad desapareció. No es un corto ni un defecto de la PCB ni del encoder — fue la medición invalidada por tener la placa activa (el multímetro detecta caminos falsos a través de R3/R4 y la ESP32 corriendo). **Lección:** cualquier prueba de continuidad en esta placa se hace con USB y 12V totalmente desconectados. Pendiente: repetir la identificación del cable ya desenergizada y crimpar la carcasa nueva para J2 (orden: 1 M2, 2 GND, 3 C2/B, 4 C1/A, 5 VCC, 6 M1).

### 2026-12-02
- La usuaria volvió a verificar los motores Z e Y: Y funcionó bien, luego Z no giró, y al regresar a probar Y tampoco. Sin nada raro en la fuente (12.0V, ~0A en reposo, modo CV) ni señales de daño (sin calor/ruido/olor) — descartado problema eléctrico. **Causa real: al alternar las pruebas no se volvió a subir el sketch correspondiente** (`prueba_motor_z_p1.ino` vs `prueba_motor_y_p2.ino`, pines distintos); el ESP32 se quedó con el sketch de un motor mientras se probaba el conector del otro. Confirmado y resuelto por la usuaria: subiendo el sketch correcto, **ambos motores vuelven a girar bien**. No hay hallazgo de hardware nuevo; queda como nota para no repetir la confusión.

### 2026-12-01
- Se migra el proyecto a un repo de GitHub (`anapaumen/Produccion_electronica`, público) para seguirlo desde otra computadora. 5 agentes en paralelo auditaron y documentaron el proyecto completo: se crearon `docs/CONTEXTO_ROBOT.md`, `docs/CONTEXTO_GUANTE.md`, `docs/CONTEXTO_FIRMWARE.md`, `docs/CONTEXTO_PENDIENTES.md` y `CONTEXTO_RAPIDO.md` (punto de entrada para una sesión nueva).
- La auditoría encontró y se corrigieron 3 inconsistencias reales en este archivo:
  1. `ENVIAR_CLICS` decía `false`; el código real tiene `true` (clics del mouse ya habilitados, no solo el cursor).
  2. El pendiente de firmware "corregir pines de botones" seguía abierto aunque ya se resolvió el 2026-11-20.
  3. Tres ítems de "Antes de pedir a JLC" (aplicar cambios de esquemático/layout, Gerbers/BOM/CPL, vista previa de ensamblado) seguían marcados como abiertos aunque las placas ya llegaron fabricadas y armadas — no podían seguir pendientes.
- Hallazgo menor sin corregir (solo informativo): `docs/revision_pcb/VERIFICACION_ESQUEMATICO_FINAL_3_agentes.md` (2026-10-23) trae un snippet de firmware con los pines de la garra viejos (`AIN1=4, PWM=15`), de antes del intercambio IO15/IO4 del 2026-10-24. No es la fuente de verdad, no se tocó.
- `CLAUDE.md` se actualiza con el flujo de sincronización del repo (pull antes de empezar, commit + push al terminar cada sesión con avances), para que ambas computadoras/sesiones de Claude vean siempre el mismo estado.
- Se agrega `firmware/` al repo con copia de los 4 sketches reales (`mouseconadapparagarra.ino`, `pruebareceptora.ino`, `i2c_scanner_guante.ino`, `air_mouse.ino` histórico), copiados desde `Documents\Arduino\...`. Los proyectos de Altium (robot) y KiCad (guante) **no se subieron**: la usuaria los agregará ella misma desde la otra computadora. Las bibliotecas (`Adafruit_MPU6050`, `ESP32_BLE_Mouse`) tampoco están en el repo; instalar aparte.
- Un colaborador ("Jordi") subió al mismo repo, en paralelo, el proyecto KiCad completo del guante (`kicad_guante/`, con esquemático/PCB/Gerbers/BOM/CPL) y una nueva regla de registro de chats por sesión en `docs/chats/`. Se fusionó sin conflictos.

### 2026-12-01 (sesión en la PC de la usuaria, usuario del sistema "jordi")
- Se clonó el repo y se cargó el KiCad del guante en `kicad_guante/` (KiCad 10.0; ver `kicad_guante/LEEME_KICAD.md`: requiere la librería `PCM_fab`, se vaciaron las lib-tables con rutas de `C:/Users/jorge`, `.gitignore` para `*.lck`). Se agregó la regla de registrar chats en `docs/chats/` (ver `CLAUDE.md`); el chat completo de esta sesión está en `docs/chats/2026-12-01_sesion_jordi-pc.md`.
- **Revisión del KiCad (netlist exportada con kicad-cli 10.0.5):** esquemático y PCB coinciden con la documentación; sin errores. Detalle: J2 (MPU) pin 8 = 3.3V, 7 = GND, 6 = SCL, 5 = SDA, pines 1-4 sin conexión; con los dedos hacia arriba el pin 8 queda arriba. La serigrafía no tiene texto de orientación (mejora posible en una futura revisión).
- **Mediciones (Hioki):** puntas juntas = 0.4 Ω. Continuidad de pistas ESP32→J2 buena (~0.2 Ω). Sin alimentación: SDA/SCL/VCC contra GND en MΩ (sin corto físico).
- **Prueba del sketch `mouseconadapparagarra.ino` (compilado y subido desde esta PC con arduino-cli 1.5.1, COM3):** arranca bien (ESP-NOW, BLE, botones HIGH en reposo; los envíos ESP-NOW "fallidos" son normales sin receptora). **Con el MPU puesto en la placa vieja:** `mpu.begin()` fallaba con `i2c.master: probe device timeout` y `firmware/diagnostico_lineas_i2c` mostró **SDA (IO21) y SCL (IO22) en LOW incluso con pull-up interno**.
- **Hallazgo/hipótesis:** la usuaria detectó que al resoldar el MPU levantó anillos de cobre y varios pines del módulo ya no tenían continuidad → probable causa de los MPU "quemados": **GND del módulo flotando/intermitente** con VCC/SDA/SCL conectados. Decisión de la usuaria: desoldar todo y rearmar en una **placa nueva**.
- **Resultado al cierre:** placa nueva soldada completa; **continuidades en orden** (según la usuaria). **Aún NO se ha energizado ni probado la placa nueva** (sin escáner I2C ni mouse). La ESP32 tiene cargado `diagnostico_lineas_i2c` (no el sketch del mouse).
- Biblioteca `ESP32_BLE_Mouse` (T-vK) no compila con el core ESP32 3.x: se aplicó un parche de 2 líneas, documentado en `firmware/NOTA_BLE_MOUSE_PARCHE.md` (hay que repetirlo en cualquier computadora donde se instale). Compilar con `--fqbn esp32:esp32:esp32 --board-options PartitionScheme=huge_app` (core 3.3.2 aquí).
- **Siguiente (en la otra computadora o aquí):** 1) con la placa nueva, USB, medir 3V3, VCC del módulo, SDA/SCL en reposo (~3.3 V) y temperatura del chip (máx. 1 min); 2) subir `i2c_scanner_guante.ino` → 0x68; 3) subir `mouseconadapparagarra.ino`, calibrar (guante quieto ~5 s), emparejar el Bluetooth y probar cursor y clics; 4) soldar R1 (47 kΩ), C2 (100 nF) y la pantalla (según la usuaria, aún sin poner) y programar flex/pantalla.

### 2026-12-01 (continuación, escáner I2C en la placa nueva)
- **Se ejecutó el paso 2 de arriba:** con la placa nueva ya soldada, se subió `i2c_scanner_guante.ino` y el escáner detecta el MPU6050 en **0x68**, de forma estable (varias lecturas seguidas cada 2 s, sin "Nada respondió"). Confirma que el GND dejó de flotar y que la reparación (placa nueva + continuidad revisada) funcionó.
- Fase 3 (MPU) queda confirmada a nivel de bus I2C. Sigue el paso 3: subir `mouseconadapparagarra.ino`, calibrar y probar botones + MPU juntos en esta placa nueva (antes de eso, falta el paso 1 de mediciones con USB puesto, por si no se hizo ya).

### 2026-12-01 (continuación, Air Mouse completo funcionando)
- **Se ejecutó el paso 3: se subió `mouseconadapparagarra.ino` a la placa nueva del guante y se probó el Air Mouse completo — botones y MPU funcionando juntos.** La usuaria confirma que el cursor (por giroscopio) y los clics funcionan correctamente.
- **Fase 3 (MPU) queda completa.** Cierra también el episodio de reparación: MPU dañado por GND flotante al resoldar → placa nueva → escáner I2C en 0x68 → sketch principal probado con éxito.
- Sigue pendiente: soldar R1 (47 kΩ), C2 (100 nF) y la pantalla en la placa nueva (aún sin poner), y programar flex/pantalla.

### 2026-12-01 (proyecto Altium del robot cargado al repo)
- La usuaria entregó `Motores.zip` (proyecto Altium del robot, carpeta `Motores/`). Se descomprimió en `altium_robot/` dentro del repo, **excluyendo `History/`** (versionado local de Altium, ~120 MB de respaldos `.PcbDoc.Zip`/`.PrjPcb.Zip`/`.BomDoc.Zip`, se regenera solo) y `__Previews/` (caché de vista previa). Se agregaron esas rutas a `.gitignore` para que no se vuelvan a subir si alguien recomprime el proyecto completo.
- `Sheet1.SchDoc` y `PCB1.PcbDoc` son binarios propios de Altium (OLE compound file): **no se pueden leer como texto ni abrir sin Altium Designer instalado.** Sí se pudieron leer y verificar como texto plano: `Motores.PrjPcb` (config de proyecto), `Motores.BomDoc`, y todo `Project Outputs for Motores/` (Gerbers, taladros, pick & place, BOM en `.xlsx`, reporte DRC).
- **Verificación cruzada contra la documentación existente — todo coincide, sin inconsistencias encontradas:**
  - DRC (`Design Rule Check - PCB1.drc`, corrido 2026-10-24): **0 violaciones** en las 18 reglas (clearance, cortos, ancho de pista, anillo mínimo, hole-to-hole, antenas, etc.).
  - Clases de red del DRC coinciden con `docs/CONTEXTO_ROBOT.md`/`docs/REGLAS_DISENO_JLC_ALTIUM.md`: `Potencia` (gap 0.3mm, ancho 1.5–3mm, preferido 2mm), `Motor` (ancho 0.8–2mm, preferido 1mm), `3.3V` (ancho 0.4–1mm, preferido 0.5mm).
  - Pick & place confirma los componentes y posiciones documentados: U0 ESP32-DevKitC, U1/U2 DRV8825, U3 ROB-14450 (TB6612FNG), D1 SS54FSH, J1 bornera, J2 header 6 pines (JGA+encoder), P1/P2 headers 4 pines, R1–R4 10kΩ, C1 470µF, C2/C3 100µF, C4/C5 100nF.
- Se actualizó `docs/CONTEXTO_ROBOT.md` (sección nueva "Proyecto Altium en el repo") y `CLAUDE.md` (árbol de estructura) para reflejar `altium_robot/`.

### 2026-12-01 (primera prueba de motor en la placa del robot — motor Z / P1 / U1)
- La usuaria ya tenía la placa del robot completamente soldada, solo faltaba conectar los motores. Se guio paso a paso la primera prueba de un actuador, empezando con baja potencia (regla de seguridad del proyecto).
- **Fuente de banco:** GW Instek GPE-3323, modo **Independent** confirmado, CH1 a 12.0V con límite de corriente 1.0A. Conectada a J1 (pin1=`12V`+, pin2=`GND`−, confirmado contra `esquematico/CONEXIONES_VERSION_FINAL_2026-10-24.md`).
- **Incidente sin daño:** en un primer intento se conectó la polaridad invertida en J1. La fuente marcó 0A — el diodo D1 (protección contra polaridad invertida, en serie entre J1 pin1 y la red `12V VM`) bloqueó el paso de corriente como está diseñado. Se corrigió la polaridad y se continuó sin problema. Confirma en la práctica que la protección de D1 funciona.
- **Identificación de bobinas:** los 4 cables del motor 17HS4401 (ya terminados en conector con carcasa de pines hembra, agrupados por pares de fábrica) se identificaron por continuidad con multímetro (~1.5Ω por par, sin continuidad entre pares). Se conectó a P1; no importa qué par va en pines 1-2 vs 3-4 (es simétrico, a lo más invierte el sentido de giro, corregible después en firmware).
- **Ajuste de VREF (U1):** con la ESP32 alimentada por USB (necesario porque el riel de 3.3V que usa el divisor del VREF sale de la propia ESP32, no de los 12V) y los 12V puestos, se midió VREF en el trimpot de U1: **1.657V de fábrica → ajustado a ~0.257V** (límite de corriente ≈0.5A, valor bajo de arranque). Nota de proceso: hubo una lectura inicial confusa porque el multímetro estaba en modo Amperios en vez de Voltios DC; se corrigió sin daño (la fuente limita a 1A).
- **Sketch de prueba creado:** `firmware/prueba_motor_z_p1/prueba_motor_z_p1.ino` — pines STEP=26, DIR=25, EN=33 (activo en bajo). Arranca con el driver deshabilitado; al mandar `g` por Monitor Serie (115200 baud) habilita el driver, da 400 pasos lentos (2ms entre pasos) y lo deshabilita de nuevo.
- **Resultado:** el motor **giró correctamente**, consumo de la fuente bajo (0.01–0.02A) durante el giro, sin calentamiento perceptible en el motor ni en el DRV8825. Primera prueba de motor del proyecto, exitosa.
- **Sigue:** repetir el mismo proceso completo (continuidad de bobinas, VREF de U2, conexión a P2, prueba de giro) para **motor Y**. Después, la garra (J2) y el firmware de jog/cero/límites por software.

### 2026-12-01 (segunda prueba de motor en la placa del robot — motor Y / P2 / U2)
- Mismo proceso que con motor Z: pares de bobinas del segundo 17HS4401 identificados por continuidad (~1.5Ω por par), conectados a P2.
- **VREF de U2** medido y ajustado con el trimpot del módulo: de fábrica a **~0.24V** (límite de corriente ≈0.48A), prácticamente igual al de U1.
- A diferencia de Motor Z, el **EN de U2 no está conectado a la ESP32** (por diseño, el driver queda siempre habilitado). Al conectar el motor y energizar, se sintió la corriente de retención (eje "duro") de inmediato, con 0.08A de consumo — bajo y seguro, sin calentamiento en el motor ni en U2.
- **Sketch de prueba creado:** `firmware/prueba_motor_y_p2/prueba_motor_y_p2.ino` (STEP=32, DIR=27, sin control de EN).
- ⚠️ **Falla intermitente investigada:** al probar ambos motores en P1 (los dos giraron bien) y luego en P2, el motor no giraba las primeras veces en P2 (el Monitor Serie mostraba "Girando..." pero sin movimiento físico) y después sí funcionó. Se sospechó que el EN flotante de U2 pudiera leer un estado indefinido. Se probaron 4 ciclos de apagado/encendido completos después, y **giró las 4 veces sin falla** — esto apunta más a un conector de P2 mal asentado en ese momento (por el ir y venir de probar los dos motores) que a un problema eléctrico del EN flotante, aunque no se descarta del todo. **Queda pendiente, si vuelve a fallar de forma intermitente:** poner un jumper del pin EN de U2 a GND para fijarlo habilitado permanentemente.
- **Resultado final:** Motor Y **giró correctamente, lento y parejo**, igual que Motor Z. Los dos motores paso a paso del robot quedan confirmados funcionando.
- **Sigue:** la garra (J2 — cable armado por función con multímetro, VCC→pin5, GND→pin2, es crítico y aún no se ha tocado) y firmware más completo (jog manual en ambos sentidos, comando "fijar cero", límites por software).

### 2026-11-30
- La usuaria compró el módulo MPU6050 de reemplazo (ver entrada 2026-11-20, diagnóstico del módulo dañado). Pendiente: soldarlo a la placa del guante y volver a correr el escáner I2C / el sketch principal para confirmar que ya se detecta.

### 2026-11-20 (noche, placa del guante ya armada)
- Primera conexión de la placa armada: el MPU funcionaba pero los botones no.
- Se subió el código con los pines de botones corregidos (IZQ 32, DER 33, RUEDA 25) → **botones quedaron funcionando**, pero a partir de ahí **el MPU dejó de responder** (no se tocó nada físico entre un cambio y otro, solo se subió código).
- Diagnóstico paso a paso: `i2c_scanner_guante.ino` → "Nada respondió en el bus I2C"; continuidad SDA→GPIO21 y SCL→GPIO22 bien; sin cortos entre pines del MPU (SDA-SCL, SDA-GND, SDA-VCC, SCL-GND, SCL-VCC); apagado completo 10 s no lo arregló (descarta bus trabado por software); voltaje DC en reposo: **SCL atorado cerca de 0 V** (debería estar cerca de 3.3 V).
- **Conclusión: el módulo MPU6050 de la placa armada está dañado** (hipótesis: estática o microestrés al manipular la placa cerca de las soldaduras mientras se revisaban los botones), no es cableado, código ni soldadura hacia la ESP32. Se necesita reemplazarlo. Mismo patrón que ya había pasado con el prototipo fresado anterior (lecturas en cero/congeladas).
- Esta entrada quedó pendiente de registrar porque la sesión se cortó antes de guardarla; se agrega ahora (2026-11-30) junto con la compra del reemplazo.

### 2026-11-20 (tarde, llegada de las placas)
- **Llegaron ambas placas (guante y robot) y ya están completamente soldadas/armadas.** Fase 1 (Hardware y versiones) se marca completa.
- La usuaria encontró la bornera J1 del robot (x2, 2 pines) que faltaba comprar: ya no está pendiente.
- **Único pendiente de compra que queda en todo el proyecto: C2 del guante (100 nF 0805) y MT3608 (boost LiPo → 5.0V).**
- Siguiente: con las placas armadas, retomar la Fase 3 (MPU) y las pruebas físicas de la lista "Al armar" (cable del JGA por función, encoder a 3.3V, bobinas de los 17HS4401, continuidad de botones del guante, RSSI de la receptora). El ajuste del MT3608 a 5.0V queda pendiente hasta comprarlo.

### 2026-11-16
- Auditoría de compras con 3 agentes independientes (uno de ellos "abogado del diablo", exigiendo declaración explícita y reciente antes de marcar "ya tiene"; otro enfocado en conectores/mecánica). Metodología: para cada componente, usar la entrada MÁS RECIENTE del historial que lo mencione.
- Los tres coinciden en:
  - **JLC coloca (no es compra de la usuaria):** D1, R1–R4, C4, C5 del robot (parte del PCBA pagado; confirmado 2026-11-10).
  - **YA TIENE (confirmado):** robot C1 (470 µF Ø10×13.5) y C2/C3 (100 µF Ø8); guante C1 (470 µF ~Ø8), R1 (47 kΩ) y TP4056; botones SW2/SW3/SW4 del guante.
  - **FALTA COMPRAR (confirmado):** robot J1 (bornera 2 pines, x2); guante C2 (100 nF 0805) y MT3608 (boost 5V).
  - **SIN CONFIRMAR (nunca se declaró ni "ya tiene" ni "falta comprar"):** robot J2 (header 1×6 JGA+encoder), P1/P2 (headers motores), módulos DRV8825 ×2 y TB6612/ROB-14450; guante LiPo 1S, conectores J1–J6, SW1 (interruptor), pantalla ST7789.
- Zona gris (2 de 3 agentes dicen "ya tiene" por inferencia funcional, 1 lo deja "sin confirmar" por criterio estricto de solo aceptar declaración literal):
  - Ambos ESP32 (robot y guante): cargaron programa y corrieron la prueba ESP-NOW, pero nunca hay una frase explícita de posesión como la del TP4056.
  - Sensor flex y MPU6050: vienen del prototipo fresado anterior (se probaron ahí, incluso con fallas), pero ningún agente encontró una declaración explícita de compra.
  - SW5 (selector de modo): mismo tipo de pieza que SW2–SW4 (confirmados como "la usuaria tiene los correctos"), pero nunca se nombró por designador en esa confirmación.
- Se agregó el checklist "Compras / posesión sin confirmar" en Pendientes inmediatos con los ítems sin trazabilidad explícita, para no perderlos.
- **La usuaria confirma (2026-11-16) que ya tiene todos los ítems de esa lista:** robot J2, P1/P2, módulos DRV8825 ×2 y TB6612/ROB-14450; guante LiPo 1S, conectores J1–J6, SW1, SW5, pantalla ST7789, sensor flex, MPU6050; y ambos ESP32. Único pendiente de compra que queda vigente en todo el proyecto: robot J1 (bornera, x2), guante C2 (100 nF 0805) y MT3608.

### 2026-11-14
- La usuaria nota que falta el MT3608 (convertidor boost del guante) en la lista de compras. Se agrega a pendientes: no estaba confirmado como comprado ni como ya existente en almacén.

### 2026-11-13
- La usuaria va a comprar componentes. Se revisó qué falta comprar según la lista del 2026-11-10 y se le dio una guía de compra (bornera J1 del robot y C2 del guante).
- Se confirma que ya tienen **ambos** C1: el del guante (470 µF, ~Ø8) y el del robot (470 µF, Ø10×13.5mm, Nichicon UCL1V471MNL1GS, ref. JLC C2162891). No hace falta comprar ninguno.

### 2026-11-04
- Sesión retomada. Sin avances técnicos nuevos registrados. Sketches sin cambios desde 2026-10-22. Nueva captura `Downloads\WhatsApp Image 2026-11-04 at 21.18.52.jpeg`: render de JLC de la placa flex con refuerzo en la palma y los 3 rectángulos de botón, con agujeros pequeños visibles en los pines. No dice en qué etapa está el pedido. **La usuaria confirma que ya pagó las dos placas (guante y robot).** JLC mandó el archivo de producción del guante para aprobarlo; la usuaria va a enviar la imagen para revisarla antes de aprobar.
- **Revisión de las imágenes para aprobar (2026-11-04):** robot (`Downloads\s.jpeg`): C4, C5, R2 y D1 dibujados con cuerpo; C1, C2 y C3 solo muestran los pads, sin cuerpo ni franja, así que no se puede ver su polaridad. D1 tiene el punto de serigrafía arriba (lado de 12V VM), pero la franja no se distingue a esa resolución. No se ven R1, R3 ni R4. No aprobar hasta ver de cerca D1, los electrolíticos y R1/R3/R4. Guante (render 21.18.52): refuerzo en la palma y los 3 botones, agujeros en todos los pines y ventanas de R1/C2/C1 abiertas; coincide con lo esperado a baja resolución. Los 2 pines de arriba del dedo medio se ven distintos (puntos negros en vez de anillos): revisar de cerca.
- **2026-11-04, 22:05:** con el zoom del dedo medio se ve el agujero circular en los 4 pines; el tono más oscuro del par de arriba es del render. **Guante: se puede aprobar.** La usuaria dice que **C1, C2 y C3 del robot los soldarán ellos** (no JLC): la franja va hacia GND. R1, R3 y R4 sí están en la vista previa. Robot: solo falta ver de cerca la franja de D1 (debe ir arriba, junto al punto de serigrafía, hacia 12V VM) antes de aprobar.
- **2026-11-04, 22:15:** zoom de D1: la franja está arriba, junto al punto de serigrafía; JLC marca "−" arriba (cátodo, hacia 12V VM) y "+" abajo (ánodo, pista desde el 12V de J1). **Robot: se puede aprobar.** Revisión con 3 agentes: robot APROBAR, guante APROBAR, abogado del diablo APROBAR CON RESERVAS (sin bloqueantes). Hallazgo: en la vista previa del robot sigue el punto de serigrafía junto al pad derecho de C1 (el de GND), que se había dado por borrado el 2026-10-31; puede ser un Gerber anterior. Solo afecta a la serigrafía. Al soldar C1, el + va del lado del chaflán (izquierdo, 12V VM) y la franja hacia el pad del punto (GND); confirmar con multímetro. Siguiente: esperar las placas; al armar, seguir la lista "Al armar" de este archivo.

### 2026-10-24 / 25
**Robot (Altium)**
- Se crean las reglas de diseño JLC → Altium (`docs/REGLAS_DISENO_JLC_ALTIUM.md`) y se guía la configuración de Net Classes, anchos, separaciones, vías y Polygon Connect.
- Layout hecho por la usuaria. Errores de DRC resueltos:
  - Clearance de EN_U1: se re-ruteó la pista de potencia.
  - Silk To Solder Mask: regla en 0.15 mm.
- **DRC sin errores.** Anchos verificados (12 V 2 mm, motor 1 mm), unas 9 vías GND y sin conexiones sin rutear.
- La usuaria **confirma** los cambios de P1/P2 (pines 3-4), IO15/IO4 y las etiquetas de red → `CONEXIONES_VERSION_FINAL_2026-10-24.md`.
- Capacitores:
  - C2 del Altium era Nichicon (no está en JLC) con huella de 8 mm → se conserva la huella y se pide C569485.
  - C1 (huella de 10 mm) y C4/C5 (0805) sirven tal cual.
- Decisiones: sin recorte de antena, sin agujeros M3, serigrafía solo en J1/J2.

**Guante (KiCad)**
- La usuaria entregó el md de conexiones y el esquemático.
  - El md decía que R1 iba a 3.3V. **Era un error del md:** el esquemático siempre tuvo R1 a GND. Claude lo dio por cierto sin ver el esquemático; desde entonces se revisa contra las capturas.
  - **Error real corregido:** J4 no tenía GND → J4 pin 2 a GND, J4 pin 1 a SW1 pin 3.
- Sensor flex revisado por 3 agentes: funciona. R1 = 47 kΩ y C2 = 100 nF (huella 0805) agregados.
- Batería: se evaluaron LiPo directa (no alcanza), pila de 9 V y LiPo recargable de 9 V. **Decisión final: LiPo 1S + TP4056 (el que ya tiene) + MT3608 a 5 V.** El LM2596 se descartó porque es reductor.
- **Revisión de la PCB por 5 agentes** (`docs/REVISION_PCB_GUANTE_5_agentes_2026-10-24.md`):
  - Pines de la ESP32 ✅ y alimentación ✅.
  - Obligatorios: SW1, huella de botones y huella de C2.
  - **Resultado:**
    - botones → la usuaria tiene los correctos;
    - C2 → ya tenía la huella 0805;
    - **SW1 → error real, corregido**: el pin 1 de la huella está al centro, así que VIN pasó al pin 1.
- Pistas de 0.4 mm en todo el guante: correcto.

### 2026-10-23
- **Rediseño mínimo desde la v1** a pedido de la usuaria (proyecto escolar, simple): cuestionario de 15 preguntas y propuesta de 7 cambios.
- **Auditoría de 5 agentes** (simplicidad, eléctrico, ESP32, fabricación JLC, uso real): se confirman los 7 cambios. Corrigieron partes que no están en JLC (C1, C2/C4) y el conector JST PH.
- Decisiones de la usuaria:
  - ESP32 por USB, sin fusible y sin finales de carrera (reconfirmado).
  - EN de Z a IO33; EN de Y sin conectar; STEP de Y a IO32; 1/16 de paso.
  - P3 renombrado a J2, como header hembra con orden propio.
  - C3/C5 sí, C6 no.
  - R2 con pines invertidos (sin efecto); pull-ups del encoder renumerados a R3/R4.
- **La usuaria confirma que su esquemático en Altium coincide** con `CONEXIONES_VERSION_FINAL_2026-10-23.md`.
- **Verificación por 3 agentes** (pinouts, funcionamiento, abogado del diablo): el esquemático va a funcionar, sin correcciones obligatorias. Condición crítica: armar el cable de J2 por función.
- Se crearon el checklist de layout y el diagrama de acomodo.

### 2026-10-22
- **Revisión de la PCB por 3 equipos de agentes** (`docs/revision_pcb/`). Hallazgo principal: RST+SLP de los DRV8825 sin voltaje → drivers dormidos. El análisis previo de Claude estaba equivocado (el pull-up en SLP es del A4988, no del DRV8825).
- Esquemático actualizado por la usuaria hasta v5; v1 archivada.
- **Sketch del guante** (`mouseconadapparagarra.ino`):
  - botones presionar/soltar, heartbeat de 100 ms y corrección de deriva;
  - diagnóstico por serie;
  - ESP-NOW con secuencia y callback;
  - reintento del MPU cada 2 s.
- **Sketch de la receptora** (`pruebareceptora.ino`): RSSI, pérdida por secuencia, resumen cada segundo.
- **Prueba ESP-NOW:** ~200 ms, en orden, 0 % de pérdida, RSSI −59 a −69 dBm.
- Decisiones de hardware: DRV8825 para los paso a paso; TB6612 para el motorreductor.
- Se creó esta carpeta de documentación.

### 2026-11-10
- La usuaria confirma que aprobaron las vistas previas de las dos placas y ya están en fabricación. Se le dio la lista completa de componentes con quién suelda cada uno: JLC solo coloca en el robot D1, R1–R4, C4 y C5; todo lo demás (C1–C3 del robot, módulos, conectores y todo el guante) es a mano.
- Compras pendientes según la usuaria: robot C2/C3 (100 µF ≥35 V Ø8, x4) y bornera J1 (x2); guante R1 47 kΩ 0805 y C2 100 nF 0805. C1 ya lo tienen (falta confirmar si es el del robot, el del guante o ambos).
- Actualización: C2/C3 del robot y R1 del guante los sacan del almacén. Solo comprar: bornera J1 del robot (x2, 2 pines, paso a confirmar en Altium ~5.08 mm) y C2 del guante (100 nF 0805).
- Bornera J1: la usuaria midió el paso en Altium = 5.08 mm (confirmado). Pines totales: robot 92 hembra + 8 macho por placa (184 + 16 para 2 placas); guante 49 pines por placa (J5/J6 30 hembra + J1 7, J2 8, J3 2, J4 2), coincide con 74 pads − 6 SMD − 3 SW1 − 16 botones.
