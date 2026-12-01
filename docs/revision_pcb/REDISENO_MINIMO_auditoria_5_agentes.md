# Rediseño mínimo desde la v1 — Auditoría de 5 agentes (2026-10-23)

> **Actualización posterior (2026-10-23):** el cable del JGA termina en pines macho del lado de la placa. **P3 pasa a header hembra 1×6 de 2.54 mm** (Sullins PPTC061LFBN-RC o Samtec SSW-106), con el mismo orden de pines de la v1; se descarta el JST PH B6B-PH-K-S en la placa. Se mantienen R4/R5 (y C6 opcional). Ver `ESTADO_ACTUAL.md`.

Partiendo del esquemático v1 (`esquematico/descripci_n_del_esquem_tico_electr_nico_2026-10-22_v1.md`) y de las respuestas de la usuaria (fuente de laboratorio con límite de corriente, JLCPCB + Altium, SMD de JLC, módulos en headers hembra, ESP32 siempre por USB, JGA 12 V 330 RPM con encoder y cable PH2.0 6 pines, el brazo Y se cae solo, movimiento suave preferible, apagar y prender ante sobrecorriente).

Auditores: 1 Simplicidad · 2 Eléctrico · 3 ESP32 y firmware · 4 Fabricación JLC/Altium · 5 Uso real en la escuela.

## Veredicto por punto

| # | Cambio sobre la v1 | 1 | 2 | 3 | 4 | 5 | Resultado |
|---|---|---|---|---|---|---|---|
| 1 | RST+SLP de U1/U2 → 3.3V | ✅ | ✅ | ✅ | ✅ | ✅ | **Indispensable** |
| 2 | C2/C4 100 µF/35 V en VMOT de cada DRV8825 | ✅ | ✅ | ✅ | ✅ (cambiar parte) | ✅ | **Indispensable** — parte JLC **C82002** |
| 3 | EN_U1 → IO33 + R2 10 kΩ a 3.3V; EN_U2 suelto | ✅ | ✅ | ✅ | ✅ | ✅ | Mantener (ya hecho) |
| 4 | STEP_U2 de IO14 → IO32 (pin 7) | ✅ | ✅ | ✅ | ✅ | ✅ | Mantener (sin componentes, mejor que resistencia) |
| 5 | M2 de U1/U2 → 3.3V (1/16 de paso) | ✅ | ✅ | ✅ | ✅ | ✅ | Mantener (sin componentes) |
| 6 | P3 → JST PH 6 pines en el orden del cable real + R4/R5 10 kΩ pull-up en encoder (+ C6 100 nF) | ✅ (C6 opcional) | ✅ | ✅ | ✅ (cambiar parte) | ✅ | Mantener — conector **B6B-PH-K-S, C131342** (THT vertical). **Orden de pines según el cable real** |
| 7 | C3/C5 100 nF en VMOT | ❌ quitar | opcional | ✅ | ✅ | ✅ | Opcional (barato, Basic de JLC) |

**Conclusión:** la propuesta se confirma. Los 7 puntos se quedan; C3, C5 y C6 son opcionales (los módulos ya traen cerámicos), pero cuestan centavos y JLC los suelda.

## Correcciones de los auditores a la propuesta de Claude

- **S6B-PH-K-S no es SMD** (es THT de entrada lateral). Usar **B6B-PH-K-S (LCSC C131342)**, THT vertical, soldado a mano.
- **Panasonic EEE-FK1V101P / Nichicon UCL1V101M no están en JLC.** Usar **C82002** (RVT1V101M0607, 100 µF 35 V, 6.3×7.7 mm, Extended). Alternativas: C72478, C3035877.
- **C1 de la v1 (UCL1V471MNL1GS) no está en JLC ni LCSC.** Sustituir por **C305383** (VT1V471M-CRG10, 470 µF 35 V, 10×10.5 mm, misma huella). Alternativa: C22387780. Confirmar stock el día del pedido.
- **R1 (CRGCQ0805J10K):** sustituir por **C17414** para que las 4 resistencias de 10 kΩ sean una sola línea de BOM.
- **D1 SS54FSH:** no verificado en JLC; puede disipar 1–2 W. Preferir SS54/SK54 en encapsulado **SMC (DO-214AB)** con cobre amplio.

## BOM mínima para JLC

| Designador | Valor | Huella | LCSC | Monta |
|---|---|---|---|---|
| R1, R2, R4, R5 | 10 kΩ | 0805 | C17414 (Basic) | JLC |
| C3, C5, C6 (opcionales) | 100 nF 50 V X7R | 0805 | C49678 (Basic) | JLC |
| C2, C4 | 100 µF 35 V electrolítico | SMD 6.3×7.7 | C82002 (Extended) | JLC |
| C1 | 470 µF 35 V electrolítico | SMD 10×10.5 | C305383 (Extended) | JLC |
| D1 | Schottky 5 A 40 V | SMC de preferencia | por confirmar | JLC |
| J1 | Phoenix 1729128 | THT 5.08 mm | — | mano |
| P1, P2 | TSW-104 o header macho 1×4 2.54 mm | THT | — | mano |
| P3 | JST B6B-PH-K-S | THT vertical 2.0 mm | C131342 | mano |
| U0 | 2 × header hembra 1×19 2.54 mm | THT | — | mano |
| U1, U2, U3 | 2 × header hembra 1×8 por módulo | THT | — | mano |

## Serigrafía y rótulos (sin componentes, recomendados por 4 de 5)

- Contorno de cada módulo con pin 1 y nombres clave (VMOT, GND, EN); posición del potenciómetro en los DRV8825; flecha "USB" en la ESP32. Un módulo insertado al revés se quema.
- "+" en C1, C2, C4; marca de cátodo en D1.
- J1: "+12V / GND" y "12 V MÁX" (el TB6612 aguanta 15 V máximo).
- "P1 = Z BASE", "P2 = Y BRAZO"; nombre de cada pin en P3.
- "USB primero / USB al final" y "No conectar motores con 12 V".

## Layout mínimo

- 12V VM y GND de potencia ≥ 1.5–2 mm o polígono; salidas de motor ≥ 1 mm; señales 0.3–0.4 mm; plano de GND.
- C2/C4 a < 5 mm de VMOT/GND de cada DRV8825; C1 junto a J1/D1; C6 junto a P3.
- Antena de la ESP32 fuera del borde o sin cobre debajo; USB hacia el borde.

## Verificar antes de mandar a fabricar

1. **Orden de los 6 cables del encoder del JGA real** (serigrafía + multímetro). El orden típico M1, GND, C1, C2, VCC, M2 tiene VCC y GND invertidos respecto a la v1 → dibujar P3 según el cable real.
2. **Que el encoder funcione a 3.3 V:** protoboard, alimentarlo desde el 3V3 de la DevKitC, girar el eje a mano y ver pulsos en IO34/IO35. Nunca alimentarlo a 5 V.
3. **Distancia entre filas de la DevKitC real** (25.4 o 22.86 mm). DRV8825: filas a 12.7 mm. ROB-14450: medir. Prueba de papel 1:1.
4. **md:** IO34 = pin 5, IO35 = pin 6 (corregir la sección 3.5 de la v1); IO32 = pin 7 solo para STEP_U2.
5. Stock de C1, C2/C4 y D1 el día del pedido; rotación de SMD en la vista previa de JLC.

## Ajustes de uso

- Fuente: **12.0 V** (nunca > 13 V). Límite **0.5–1 A** en primeras pruebas (un actuador a la vez); **3 A** en operación normal (un límite bajo puede hacer caer el voltaje y soltar el brazo).
- Vref (resistencia sensora R100 → I = 2·Vref): Z ≈ 0.50 V (1.0 A); Y ≈ 0.50–0.60 V (mínimo que sostenga el brazo). Si dice R200 → I = Vref. Revisar temperatura tras 10 min.
- Encender: USB → 12 V. Apagar: bajar el brazo a la marca y sostenerlo → 12 V → USB.

## Firmware indispensable (Arduino-ESP32 3.3.12)

- EN_Z sin glitch: `gpio_set_level(GPIO_NUM_33, 1); pinMode(33, OUTPUT);`
- AIN1/AIN2 en LOW antes del PWM; `ledcAttach(15, 20000, 10); ledcWrite(15, 0);`
- AccelStepper con `setMinPulseWidth(3)` (DRV8825 ≥ 1.9 µs), rampas de aceleración, 3200 pasos/vuelta (1/16). `loop()` sin `delay()`.
- Garra: PWM de cierre ≤ 60 %; si el encoder no da pulsos 200–300 ms, bajar a PWM de sujeción (~30 %) o frenar; tiempo máximo ~1.5 s mientras no esté el encoder. No invertir sentido sin pasar por paro.
- ESP-NOW: callback corto; si no llega mensaje en ~500 ms, detener motores.
- Encoder: PCNT con `driver/pulse_cnt.h` (o ESP32Encoder ≥ 0.11), filtro de glitches ~1 µs; no mezclar driver PCNT viejo y nuevo.
- Cero por comando tras llevar cada eje a su marca; límites por software.
