# Diseño A2 — Placa de control del robot (receptor), desde cero

> Diseñado sin conocer el esquemático actual. Solo con la lista de componentes, los requisitos de la guía y páginas de Pololu (DRV8825 #2133) y SparkFun (ROB-14450). (2026-10-22)

Convenciones: [SUP] = supuesto a verificar. [DEC] = decisión que debe confirmar la usuaria. Imprescindible = sin eso no se cumplen los requisitos.

## 0. Ideas rectoras

1. El estado seguro lo fijan las resistencias, no el firmware. En reset/arranque/carga/cuelgue los GPIO quedan en alta impedancia y las resistencias llevan cada driver a su estado seguro: Z deshabilitado, garra en standby, STEP en bajo, Y según JP3 (por defecto energizado y quieto).
2. Solo GPIO "limpios" para salidas: ningún strapping, flash, UART0 ni pines con PWM en arranque.
3. Entradas a prueba de fallo: finales y paro de emergencia NC a GND con pull-up externo (cable roto = activado = parada).
4. Lógica y potencia separadas: el buck de 5 V se alimenta antes del paro de emergencia.
5. Ningún pin de flash (6–11) ni GPIO12 se conecta.

## 1. Asignación de pines de la ESP32-DevKitC (38 pines, WROOM-32)

Numeración: pines 1–19 = J2 (desde 3V3, extremo de la antena); pines 20–38 = J3 (desde GND, extremo de la antena). DevKitC V4. [SUP] Verificar contra la serigrafía del clon.

| Pin | Rótulo | GPIO | Red / función | Justificación |
|---|---|---|---|---|
| 1 | 3V3 | — | 3V3 (LDO de la DevKitC) | VCC del TB6612, RST/SLP de los DRV8825, pull-ups, jumpers M0–M2. <20 mA. |
| 2 | EN | — | EN (huella opcional 1 µF a GND, sin montar) | Reset. |
| 3 | VP | 36 | VM_SENSE (divisor 100k/10k desde VM_SW) | Solo entrada, ADC1. |
| 4 | VN | 39 | ESTOP_SENSE | Solo entrada, pull-up externo. Errata 36/39: leer por sondeo con antirrebote. |
| 5 | IO34 | 34 | ENC_A (C1) | Solo entrada, PCNT. Pull-up externo. |
| 6 | IO35 | 35 | ENC_B (C2) | Igual. |
| 7 | IO32 | 32 | STEP_Z | Salida limpia. |
| 8 | IO33 | 33 | DIR_Z | Salida limpia. |
| 9 | IO25 | 25 | nEN_Z | Salida limpia (ADC2 solo digital). |
| 10 | IO26 | 26 | STEP_Y | Salida limpia. |
| 11 | IO27 | 27 | DIR_Y | Salida limpia. |
| 12 | IO14 | 14 | NC (reserva) | PWM en arranque: no usar para STEP/EN. |
| 13 | IO12 | 12 | NC, prohibido | Strapping MTDI. |
| 14 | GND | — | GND | |
| 15 | IO13 | 13 | nEN_Y | Salida limpia (JTAG TCK sin usar). |
| 16–18 | SD2/SD3/CMD | 9/10/11 | NC | Flash. |
| 19 | 5V | — | 5V_SYS (desde buck vía D2) | Nunca 12 V aquí. |
| 20 | GND | — | GND | |
| 21 | IO23 | 23 | Z_MAX (NC) | Sin restricciones. |
| 22 | IO22 | 22 | Y_MIN (NC) | Sin restricciones. |
| 23 | TXD0 | 1 | NC | UART0. |
| 24 | RXD0 | 3 | NC | UART0. |
| 25 | IO21 | 21 | Y_MAX (NC) | Sin restricciones. |
| 26 | GND | — | GND | [SUP] NC en algunos clones. |
| 27 | IO19 | 19 | GARRA_STBY | Pull-down externa → standby por defecto. |
| 28 | IO18 | 18 | GARRA_PWM (LEDC 20 kHz) | Salida limpia. |
| 29 | IO5 | 5 | DRV_nFAULT (FLT_Z y FLT_Y en OR cableado) | Strapping con default alto; FLT de Pololu con pull-up a 3V3 vía 10k → compatible. Solo entrada. |
| 30 | IO17 | 17 | GARRA_IN2 (AIN2 + BIN2) | [SUP] En WROVER es PSRAM. |
| 31 | IO16 | 16 | GARRA_IN1 (AIN1 + BIN1) | Igual. |
| 32 | IO4 | 4 | Z_MIN / home Z (NC) | Strapping no crítico. |
| 33 | IO0 | 0 | NC (BOOT) | |
| 34 | IO2 | 2 | LED_STATUS (1 kΩ + LED a GND) | El LED a GND actúa como pull-down: compatible con descarga. |
| 35 | IO15 | 15 | NC (reserva; opcional GARRA_ABIERTA) | Strapping MTDO, inocuo. |
| 36–38 | SD1/SD0/CLK | 8/7/6 | NC | Flash. |

10 salidas + 1 LED, 9 entradas. Libres: GPIO14 y GPIO15.

## 2. Netlist

### 2.1 Redes de alimentación
| Red | Origen | Conecta a |
|---|---|---|
| VIN_RAW | J1-1 | F1 |
| VIN_F | F1 | D1 ánodo |
| VM_PROT | D1 cátodo | C1(+), D3 TVS, entrada buck U4, J2-1 (lazo paro), JP2 "A" |
| VM_SW | J2-2 (retorno del paro NC) | U1 VMOT, U3 VM, C2, C4, C6, C7, D4 TVS, divisor VM_SENSE, JP2 "B" |
| VM_Y | Común de JP2 | U2 VMOT, C3, C5 |
| 5V_BUCK | U4 VOUT | C8, D2 ánodo |
| 5V_SYS | D2 cátodo | U0 pin 19, C9, C10, F2 (PTC) |
| 5V_ENC | F2 | P3-5, C11 |
| 3V3 | U0 pin 1 | U3 VCC, U1/U2 RST+SLP, pull-ups, jumpers M0–M2, C12, C13 |
| GND | J1-2 (estrella en C1) | Todos los GND |

### 2.2 U1 DRV8825 (eje Z)
| Pin | Red | Detalle |
|---|---|---|
| EN | nEN_Z → GPIO25 | R1 10 kΩ a 3V3 (vence pull-down interno 100k, ≈3,0 V): Z deshabilitado al arrancar. |
| M0 / M1 / M2 | JP_Z0/Z1/Z2 → 3V3 | Por defecto solo M2 cerrado = 1/16 [DEC]. Tabla M2M1M0: 000 completo, 001 1/2, 010 1/4, 011 1/8, 100 1/16, 1x1/11x 1/32. |
| RST, SLP | 3V3 directo | Pololu: pull-up externa en SLP ≤4.7k → conexión directa. |
| STEP | GPIO32 vía 100 Ω + 10 kΩ a GND | |
| DIR | GPIO33 | |
| VMOT | VM_SW | C2 100 µF/35 V + C6 100 nF/50 V a <10 mm. |
| A1/A2/B1/B2 | P1-1 / P1-2 / P1-3 / P1-4 | |
| FLT | DRV_nFAULT → GPIO5 | La carrier trae 1.5k serie y 10k a SLP. |
| GND ×2 | GND | |

### 2.3 U2 DRV8825 (eje Y) — igual que U1 salvo:
| Pin | Red | Detalle |
|---|---|---|
| EN | nEN_Y → GPIO13 | JP3 (3 pads): "HOLD" (defecto) = 10 kΩ a GND → Y energizado al dar potencia; "OFF" = 10 kΩ a 3V3 solo si la mecánica es autoblocante [DEC]. |
| M0–M2 | JP_Y0..2 | M2 cerrado (1/16) [DEC]. |
| RST, SLP | 3V3 | |
| STEP | GPIO26 (100 Ω + 10k a GND) | |
| DIR | GPIO27 | |
| VMOT | VM_Y (JP2: "A" = VM_PROT, el paro NO corta Y; "B" = VM_SW) | C3 100 µF + C5 100 nF. |
| A1/A2/B1/B2 | P2-1…P2-4 | |
| FLT | DRV_nFAULT (unido con U1) | |

### 2.4 U3 ROB-14450 (TB6612FNG), canales A y B en paralelo
El bloqueo del JGA suele superar 1.2 A [SUP]; Toshiba permite paralelo (~2.4 A).
| Pin | Red |
|---|---|
| VM | VM_SW + C4 100 µF/25 V + C7 100 nF |
| VCC | 3V3 |
| GND ×3 | GND |
| AO1+BO1 | MOT_1 → P3-1 |
| AO2+BO2 | MOT_2 → P3-6 |
| PWMA+PWMB | GPIO18 + 10 kΩ a GND |
| AIN1+BIN1 | GPIO16 + 10 kΩ a GND |
| AIN2+BIN2 | GPIO17 + 10 kΩ a GND |
| STBY | GPIO19 + 10 kΩ a GND |

Tabla TB6612: H/L/PWM/H = sentido 1; L/H/PWM/H = sentido 2; H/H = freno; L/L/H = rueda libre; STBY L = standby. PWM bajo = freno en corto.

### 2.5 Conectores de motores
P1/P2: 1 = A1 (negro [SUP]), 2 = A2 (verde), 3 = B1 (rojo), 4 = B2 (azul). Conector al revés solo invierte el sentido.

P3 (orden típico del cable [SUP]):
| Pin | Señal | Red |
|---|---|---|
| 1 | M1 | MOT_1 |
| 2 | GND encoder | GND |
| 3 | C1 | → D5 BAT54 (cátodo hacia encoder) → GPIO34; 4.7 kΩ a 3V3 y 1 nF a GND del lado ESP32 |
| 4 | C2 | → D6 BAT54 → GPIO35 (igual) |
| 5 | VCC | 5V_ENC (PTC F2 0.1 A desde 5V_SYS, C11 1 µF) |
| 6 | M2 | MOT_2 |

Razón: muchos Hall necesitan ~4.5 V [SUP]; con diodo + pull-up a 3.3 V la entrada es segura con encoder colector abierto o push-pull de 5 V.

### 2.6 J1, D1, C1, R1
J1-1 = +12 V (rotular), J1-2 = GND estrella. D1: ánodo VIN_F, cátodo VM_PROT. C1: + VM_PROT, − GND. R1: pull-up de nEN_Z.

### 2.7 Conectores añadidos
| Conector | Pines | Función |
|---|---|---|
| J2 (Phoenix 1729128) | 1 = VM_PROT, 2 = VM_SW | Lazo de potencia del paro NC; sin paro, puente rotulado. |
| P4 (Z) | 1 Z_MIN, 2 GND, 3 Z_MAX, 4 GND | Finales Z |
| P5 (Y) | 1 Y_MIN, 2 GND, 3 Y_MAX, 4 GND | Finales Y |
| P6 | 1 ESTOP_SENSE, 2 GND | Segundo polo NC del paro |

Cada entrada: 3V3 → 4.7 kΩ → nodo → 1 kΩ → GPIO, 100 nF a GND. Normal = BAJO; activado/cable roto = ALTO = parar.

## 3. Alimentación

```
12V ─J1─F1(5A T)─D1 SS54─┬─ VM_PROT ──C1 470µ + D3 TVS
                          ├─ U4 buck 12→5V ─D2─ 5V_SYS ─ DevKitC 5V ─(AMS1117)─ 3V3
                          │                       └─ F2 PTC ─ encoder
                          ├─ JP2 "A" ─ VM_Y ─ U2 (Y)
                          └─ J2 ═[E-STOP NC]═ VM_SW ─ U1 (Z), U3 (garra), D4 TVS, VM_SENSE
```

Protecciones:
- Polaridad D1: 1.5–2 W a 3–4 A; ≥2 cm² de cobre por pad con vías [SUP]. Bloquea regeneración → C1 y TVS la absorben.
- Sobrecorriente: F1 5 A lento antes de D1. Falla latcheada del DRV8825 se rearma quitando VM.
- Transitorios: D3 SMBJ13A en VM_PROT, D4 SMBJ13A en VM_SW. El clamp (~21 V) supera el máx. de 15 V del TB6612; la protección principal del TB6612 son C1 y C4.
- USB: D2 SS34 entre buck y pin 5V; con USB conectado gana el USB. [SUP] verificar diodo VBUS en la DevKitC.
- LDO AMS1117: 4.65 − 3.3 = 1.35 V de margen, suficiente.

Desacoplo:
| Ref | Valor | Ubicación |
|---|---|---|
| C1 | 470 µF/35 V | Junto a D1 |
| C2, C3 | 100 µF/35 V low-ESR | VMOT U1, U2 (Pololu ≥47 µF) |
| C5, C6 | 100 nF/50 V X7R | VMOT U2, U1 |
| C4 / C7 | 100 µF/25 V / 100 nF | VM U3 |
| C8 | 22 µF/10 V | Salida buck |
| C9 / C10 | 100 µF/10 V / 100 nF | Pin 5V DevKitC |
| C12 | 22 µF X5R | Pin 3V3 |
| C13 | 100 nF | VCC U3 |
| C11 | 1 µF | P3-5 |
| — | 100 nF / 1 nF / 100 nF | Cada interruptor / cada encoder / VM_SENSE |

Corriente estimada [SUP]: Z 0.3 A (pico 0.8), Y 0.3 A (0.8), garra 0.2 A (≈2 A bloqueo), lógica 0.1 A (0.3). Total ≈1 A típico, ≈3.9 A pico. Fuente: 12 V ≥5 A regulada (11.4–12.6 V).

Tierras y trazado: plano GND inferior, estrella en C1/J1; pistas de potencia ≥2 mm; GND lógica lejos de retornos de motor; antena de la DevKitC fuera del borde o sin cobre debajo, lejos de cables de motor (imprescindible para ESP-NOW).

## 4. Componentes añadidos

Imprescindibles: F1 5 A lento; U4 buck 12→5 V ≥1 A (Pololu D24V10F5); D2 SS34; C2–C4 + 100 nF; C8–C13; 7 × 10 kΩ (pull-up nEN_Z = R1, JP3 de nEN_Y, pull-downs de STEP_Z, STEP_Y, STBY, PWM, IN1, IN2); JP3; jumpers M0–M2; P4, P5 + 4 finales NC con conectores con llave (JST-XH); red de interruptores (4.7k + 1k + 100 nF); D5/D6 BAT54; red de encoder (4.7k + 1 nF); serigrafía de orientación (un DRV8825 al revés se destruye).

Muy recomendados: divisor VM_SENSE; paro de emergencia de 2 polos NC + J2 + P6; D3/D4 SMBJ13A.
Recomendados: F2 PTC 0.1 A; 100 Ω en STEP; JP2; LED de estado en GPIO2; disipadores + ventilador en U1/U2; zócalos torneados.
Opcionales: LEDs de VM; 10–47 nF en bornes del JGA; C_EN 1 µF.

## 5. Cómo se cumple cada requisito

- Arranque desarmado: resistencias fijan nEN_Z alto, STEP bajo, STBY/IN/PWM bajos; ninguna salida en pines con PWM de arranque (1, 3, 5, 14, 15); Y con JP3 HOLD solo energizado sin pasos (el rotor puede ajustarse ±2 pasos completos [SUP]). Sin homing automático.
- Pérdida de enlace: firmware (rampa a cero, garra freno → STBY, desarmar, exigir flanco) + watchdog de tareas y RTC WDT.
- Y no cae: energizado al parar, en pérdida de enlace y en reset de la ESP32 (RST/SLP fijos a 3V3); JP2 = A, el paro no le quita VM. No se resuelve si falta 12 V, falla el driver o JP2 = B.
- Homing/límites: 4 finales NC independientes con fallo seguro; homing solo por petición; límites por software con distancia de frenado.
- Garra: bloqueo por encoder (PCNT) 100–200 ms [DEC] → freno → STBY; exigir soltar; tiempo máximo; limitación PWM; térmica del TB6612; canales en paralelo.
- Sin USB: buck al pin 5V; firmware sin `while(!Serial)`.
- Diagnóstico: UART0 libre; VM_SENSE, ESTOP_SENSE, DRV_nFAULT, finales, encoder, LED.
- Seguridad adicional: paro corta Z y garra; firmware lo ve y no rearma solo; nFAULT → FALLO.

## 6. Riesgos residuales

1. Y cae si falta VM; solución mecánica (sinfín/husillo, freno, contrapeso).
2. Con JP2 = A, en paro de emergencia Y solo se detiene por firmware.
3. Voltaje/corriente de bloqueo del JGA sin confirmar; si es de 6 V, PWM ≤50 %; >2.4 A ni en paralelo basta.
4. Sin realimentación de posición en Z/Y; rehacer homing tras choques.
5. Térmica del DRV8825 en retención de Y: Vref 0.5 V (1 A), máx 0.75 V sin disipador; en paso completo 71 %.
6. Sin medición de corriente de la garra; temporizador obligatorio como respaldo.
7. TSW sin llave: P3 invertido invierte la alimentación del encoder; no conectar/desconectar motores con potencia.
8. Variaciones de clones DevKitC (numeración, diodo VBUS, cap en EN).
9. Radio: depende del montaje.
10. Fuente: ~900 µF de carga capacitiva; no exceder 13.5 V; TB6612 15 V máx.
11. Errata GPIO36/39: sondeo con antirrebote.
12. El firmware sigue siendo responsable de la lógica de operación.
13. Verificar: colores del 17HS4401, orden y tensión del encoder JGA, Rθ del SS54FSH, pulls del ROB-14450, diodo VBUS de la DevKitC.
