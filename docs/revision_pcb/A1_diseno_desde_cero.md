# Diseño A1 — Placa de control del robot (receptor), versión "súper blindada"

> Diseñado sin conocer el esquemático actual. Solo con la lista de componentes y los requisitos de la guía. (2026-10-22)

**Convenciones:** [S] = supuesto/de memoria, verificar. [V] = verificado en datasheet/página del fabricante. Numeración física DevKitC 38 pines (V4): pines 1–19 = header J2 (lado 3V3), arriba (antena) → abajo; pines 20–38 = header J3, arriba → abajo (pin 20 = J3-1). [S] Comprobar contra serigrafía.

## 1. Asignación de pines de la ESP32-DevKitC (U0)

Principios: no usar strapping GPIO0/2/12/15 (GPIO12 alto en boot → flash a 1,8 V → no arranca; GPIO2 alto impide carga; GPIO0 = BOOT). Flash GPIO6–11 (pines 16–18 y 36–38) NC. UART GPIO1/3 reservados. GPIO5 y GPIO14 emiten PWM/alto en arranque → solo entradas con 1 kΩ serie, nunca STEP/EN/PWM. GPIO34–39 solo entrada sin pull-up interno → resistencias externas. GPIO36/39: errata de falsas interrupciones con Wi-Fi/ADC → solo ADC. Analógicas en ADC1; ADC2 no funciona con Wi-Fi/ESP-NOW (sí como digital). Salidas de movimiento en pines sin glitch de arranque y con estado en reset fijado por resistencias externas. GPIO16/17 válidos en WROOM-32 [S] (en WROVER son PSRAM).

| Pin físico | GPIO | Red | Dir. | Justificación |
|---|---|---|---|---|
| 1 | 3V3 | +3V3 | salida LDO | Alimenta pull-ups, VCC de U3 y encoder. Nunca se le inyecta tensión. |
| 2 | EN | NC | – | La placa trae RC y botón de reset. |
| 3 | 36 (VP) | VM_SENSE | ADC1_CH0 | Mide bus de motores tras paro de emergencia. Solo lectura analógica. |
| 4 | 39 (VN) | I_GARRA (opcional) | ADC1_CH3 | Sensor de corriente de la garra; si no se monta, 100 kΩ a GND. |
| 5 | 34 | ENC_A | in | PCNT. Pull-up externo. |
| 6 | 35 | ENC_B | in | Igual. |
| 7 | 32 | Y_STEP | out | Sin función de arranque. |
| 8 | 33 | Y_DIR | out | Sin función de arranque. |
| 9 | 25 | Y_nEN | out | ADC2 como digital. |
| 10 | 26 | Z_STEP | out | Ídem. |
| 11 | 27 | Z_DIR | out | Ídem. |
| 12 | 14 | LIM_Z | in | PWM en arranque → solo entrada, 1 kΩ serie. |
| 13 | 12 | NC | – | Strapping MTDI. Prohibido. |
| 14 | GND | GND_L | – | – |
| 15 | 13 | Z_nEN | out | Sin glitch de arranque. |
| 16–18 | 9, 10, 11 | NC | – | Flash. |
| 19 | 5V | +5V_ESP | entrada | Desde buck por D2. |
| 20 | GND | GND_L | – | – |
| 21 | 23 | DRV_WAKE (nSLEEP+nRESET U1 y U2) | out | Barrera maestra de drivers paso a paso. |
| 22 | 22 | G_AIN1 | out | – |
| 23 | 1 (TX0) | NC | – | Monitor serie. |
| 24 | 3 (RX0) | NC | – | Monitor serie. |
| 25 | 21 | G_AIN2 | out | – |
| 26 | GND | GND_L | – | – |
| 27 | 19 | G_PWMA | out (LEDC) | – |
| 28 | 18 | G_STBY | out | Barrera de la garra. |
| 29 | 5 | LIM_Y | in | Strapping solo SDIO; PWM en arranque → solo entrada, 1 kΩ serie. |
| 30 | 17 | Z_nFLT | in | Sin pull interno. |
| 31 | 16 | Y_nFLT | in | Ídem. |
| 32 | 4 | BRAKE_Y (opcional) | out | Pull-down en reset + pull-down externo. |
| 33 | 0 | NC | – | BOOT. |
| 34 | 2 | NC (punto de prueba) | – | Strapping. |
| 35 | 15 | NC (punto de prueba) | – | Strapping (log de arranque). |
| 36–38 | 8, 7, 6 | NC | – | Flash. |

## 2. Netlist

**Redes de potencia**
- +12V_IN: J1-1 → F1 → D1 (ánodo).
- +12V_BUS: cátodo de D1 → TVS1, C1, entrada buck U4, divisor VM_SENSE (opción A), entrada de SW_ESTOP.
- VM_MOT: salida de SW_ESTOP (NC) → VMOT U1/U2, VM U3 (si motor de 12 V), bobina del freno, divisor VM_SENSE (opción B, recomendada).
- GND_P y GND_L unidas en un solo punto (negativo de C1, junto a J1-2).

**J1:** J1-1 = +12V_IN, J1-2 = GND_P. Polaridad serigrafiada.
**D1 SS54FSH:** ánodo = salida de F1, cátodo = +12V_BUS.
**C1 470 µF/35 V:** + = +12V_BUS, − = GND_P (estrella), justo tras D1.

**U1 DRV8825 (motor Z):**
| Pin | Red | Notas |
|---|---|---|
| EN | Z_nEN (GPIO13) | Imprescindible: 10 kΩ a +3V3 (vs pull-down interno 100 kΩ [V]) → deshabilitado en reset. |
| M0 | +3V3 | 1/8 = M2,M1,M0 = 0,1,1 [S] confirmar tabla. Fijo. |
| M1 | +3V3 | – |
| M2 | GND_L | – |
| RST | DRV_WAKE (GPIO23) | Pull-down interno 100 kΩ [V]. |
| SLP | DRV_WAKE (GPIO23) | Pull-down interno 1 MΩ [V]; R_WAKE 10 kΩ a GND_L (una para la red). |
| STEP | Z_STEP (GPIO26) | 10 kΩ a GND, 33 Ω serie (recomendado). |
| DIR | Z_DIR (GPIO27) | – |
| VMOT | VM_MOT | C2 100 µF/35 V + C4 100 nF/50 V a <10 mm. |
| GND (VMOT) | GND_P | – |
| B2/B1/A1/A2 | P1-4 / P1-3 / P1-1 / P1-2 | – |
| FLT | Z_nFLT (GPIO17) con 1 kΩ serie | La placa lo une a SLP con 10 kΩ [V]; válido solo con SLP alto. |
| GND (lógica) | GND_L | – |

**U2 DRV8825 (motor Y):** igual que U1 con EN = Y_nEN (GPIO25) + 10 kΩ a +3V3; STEP = GPIO32; DIR = GPIO33; FLT = Y_nFLT (GPIO16) por 1 kΩ; RST/SLP = DRV_WAKE compartida; VMOT con C3 100 µF + C5 100 nF; A1/A2/B1/B2 → P2-1…P2-4.

**P1/P2 (17HS4401):** 1 = A1 (negro), 2 = A2 (verde), 3 = B1 (rojo), 4 = B2 (azul). [S] Colores típicos; identificar pares con multímetro.

**U3 ROB-14450 (TB6612FNG)** [S] verificar orden físico:
| Pin | Red | Notas |
|---|---|---|
| VM | VM_GARRA | = VM_MOT si motor de 12 V; salida de U5 si es de 6 V. C6 100 µF/25 V + C7 100 nF. |
| VCC | +3V3 | VIH = 0,7·VCC compatible con ESP32. C8 100 nF + 10 µF. |
| GND | GND_P | – |
| AO1 / AO2 | P3-1 / P3-6 | – |
| BO1, BO2 | NC | – |
| PWMA | G_PWMA (GPIO19) | 10 kΩ a GND. |
| AIN1 | G_AIN1 (GPIO22) | 10 kΩ a GND. |
| AIN2 | G_AIN2 (GPIO21) | 10 kΩ a GND. |
| STBY | G_STBY (GPIO18) | R1 10 kΩ a GND → standby al arrancar. |
| BIN1, BIN2, PWMB | GND_L | Canal B inhabilitado. |

Opción B (solo si el datasheet de Toshiba permite paralelo): unir canales A y B para más corriente.

**P3 (motorreductor + encoder):**
| Pin | Red | Notas |
|---|---|---|
| 1 | M1 = AO1 | – |
| 2 | GND_L (GND encoder) | – |
| 3 | C1 → ENC_A | 10 kΩ pull-up a +3V3, 1 kΩ serie, 1 nF a GND → GPIO34. |
| 4 | C2 → ENC_B | Igual → GPIO35. |
| 5 | VCC encoder = +3V3 | 100 nF. [S] Confirmar Hall a 3,3 V. No usar 5 V. |
| 6 | M2 = AO2 | – |

**Conectores añadidos**
| Conector | Pines | Función |
|---|---|---|
| P4 LIM_Z | 1 = nodo, 2 = GND_L | Home y fin en serie NC; 10 kΩ a +3V3, 100 nF, 1 kΩ serie → GPIO14. |
| P5 LIM_Y | igual | → GPIO5. |
| P6 paro de emergencia | 1 = +12V_BUS, 2 = VM_MOT | Seta NC. |
| P7 freno Y (opcional) | 1 = VM_MOT, 2 = BRAKE_DRAIN | – |

Freno (opcional): Q1 AO3400A (drain = BRAKE_DRAIN, source = GND_P), gate a GPIO4 con 100 Ω serie y 100 kΩ a GND; D3 SS14 en antiparalelo con la bobina.
Divisor VM_SENSE: 100 kΩ (VM_MOT → VM_SENSE) + 22 kΩ (VM_SENSE → GND_L) + 100 nF. 12 V → ≈2,16 V.

## 3. Alimentación

J1 → F1 (5 A lento) → D1 SS54FSH → +12V_BUS (TVS1 SMBJ12A [S], C1 470 µF).
- Rama lógica: U4 buck 12→5 V ≥1 A (Pololu D24V10F5 o MP1584 a 5,0 V) → D2 SS14 → pin 19 (5V) → AMS1117 de la DevKitC → 3V3. 10 µF entrada, 22 µF salida; 10 µF + 100 nF junto al pin 19.
- Rama motores: SW_ESTOP → VM_MOT → U1/U2 VMOT, U3 VM (o U5), freno.

Por qué: la lógica sigue viva con el paro pulsado; el buck tolera caídas del bus a ≈7 V; no se lleva 12 V al LDO; D2 evita que la USB alimente al buck. [S] Verificar si la DevKitC V4 trae diodo en VBUS.

Protecciones:
- Polaridad D1: ≈0,9 W típico, ≈1,7 W pico; cobre ≥2 cm² por pad [S]. D1 bloquea la regeneración → TVS1 y C1 obligatorios.
- Sobretensión: TVS1 SMBJ12A (VBR 13,3–14,7 V [S]); TB6612 VM máx absoluto 15 V [S].
- Sobrecorriente: F1 5 A lento. Opcional: PTC 0,5 A en la entrada de U4.

Desacoplo:
| Ref | Valor | Ubicación |
|---|---|---|
| C1 | 470 µF/35 V | Entrada del bus tras D1 |
| C2, C3 | 100 µF/35 V bajo ESR | ≤10 mm de VMOT U1/U2 (Pololu exige ≥47 µF [V]) |
| C4, C5 | 100 nF/50 V X7R | VMOT U1/U2 |
| C6 / C7 | 100 µF/25 V / 100 nF | VM U3 |
| C8 | 100 nF + 10 µF | VCC U3 |
| – | 10 µF + 22 µF | Entrada/salida U4 |
| – | 10 µF + 100 nF | Pin 5V DevKitC |
| – | 100 nF | Cada nodo de límite, VM_SENSE, VCC encoder |

Corriente estimada (12 V):
| Carga | Típica | Pico |
|---|---|---|
| Motor Z (1,2 A/fase, chopper) | 0,6 A | 1,0 A |
| Motor Y (retención) | 0,6 A | 1,0 A |
| Garra JGA25-370 [S] | 0,2 A | 1,5–2 A |
| Lógica | 0,1 A | 0,2 A |
| Freno Y (opcional) [S] | 0,25 A | 0,25 A |
| Total | ≈1,8 A | ≈4 A |

Fuente recomendada: 12 V ±5 %, ≥5 A (60 W).
Ajuste DRV8825: I = 2·VREF [V]; empezar VREF ≈0,5 V (1,0 A), no pasar de 0,6 V sin disipador. Pistas de 12 V/motores ≥2,5 mm (1 oz); señales ≥0,3 mm; tierras en estrella.

## 4. Componentes añadidos

Imprescindibles: F1 5 A lento; TVS1 SMBJ12A; U4 buck 12→5 V; D2 SS14; C2–C8; R_ENZ y R_ENY 10 kΩ a +3V3 (sin ellas el DRV8825 arranca habilitado); R_WAKE 10 kΩ a GND en DRV_WAKE; R1 10 kΩ a GND en STBY; 3×10 kΩ pull-down en AIN1/AIN2/PWMA; 4 interruptores de límite NC con 10 kΩ, 100 nF y 1 kΩ por entrada; encoder 2×10 kΩ pull-up, 2×1 kΩ, 2×1 nF; 2×1 kΩ en nFLT; seta de paro NC ≥5 A + P6; divisor VM_SENSE; disipadores en U1/U2.

Opcionales: freno de resorte en Y con Q1 AO3400A + D3 + P7 (muy recomendado si la transmisión no es autobloqueante); U5 buck 12→6 V ≥2,5 A (obligatorio si el JGA es de 6 V); sensor de corriente INA180A2 + shunt 0,05 Ω → GPIO39; paralelo de canales TB6612; P-MOSFET ideal en lugar de D1; PTC 0,5 A; 33 Ω en STEP/DIR; LEDs de 12 V y 3V3; conectores con traba (JST-XH/Molex KK).

## 5. Cómo se cumple cada requisito

1. Arranque desarmado: en reset/carga los GPIO quedan en alta impedancia; DRV_WAKE baja (dormidos), nEN sube (deshabilitados), STBY baja (standby), AIN/PWM bajan (STOP). Tres barreras por driver; la de dormir funciona sin 3V3. Firmware: escribir niveles seguros antes de `pinMode(OUTPUT)`, despertar solo al armar y esperar ≥1,7 ms [S].
2. Pérdida de enlace: STBY = 0 corta la garra, ejes en rampa a cero, desarme; Y sigue energizado para no caer; Z puede deshabilitarse con su nEN independiente.
3. Eje Y: retiene par habilitado; ante reset/corte/paro, freno de resorte o transmisión autobloqueante.
4. Homing/límites: dos NC por eje en serie; cable abierto = límite tocado (fallo seguro).
5. Garra: bloqueo detectado por encoder (PCNT), timeout absoluto, opcional corriente; respaldo térmico del TB6612.
6. Sin USB: U4 + D2.
7. Diagnóstico: UART0 libre; nFLT, VM_SENSE, límites, encoder, corriente.
8. Fallos: nFLT → FALLO; rearme con pulso en DRV_WAKE.

## 6. Riesgos residuales

1. Caída de Y ante reset/corte/paro sin freno o transmisión autobloqueante (mecánico).
2. Pequeño salto al energizar un paso a paso (±1 paso completo).
3. Desconectar un motor con el driver alimentado destruye el DRV8825; los TSW no traban.
4. Datos sin confirmar: voltaje/corriente de bloqueo del JGA, corriente de la fuente, tensión del encoder, pinout ROB-14450, paralelo TB6612, encapsulado/temperatura D1, diodo VBUS DevKitC, tabla M0–M2.
5. Margen del TB6612: 15 V máx vs 12 V + regeneración.
6. Pasos perdidos: contar pasos no es realimentación; solo el homing corrige.
7. El encoder no mide fuerza; la caja JGA es reversible.
8. Calor del eje Y en retención: disipador/ventilación, VREF al mínimo útil.
9. ESP-NOW sin cifrado.
10. Sin redundancia del microcontrolador: activar watchdog; solo el paro de emergencia lo detiene si se cuelga.
11. EMI de cables de motor: cable trenzado/apantallado y estrella de tierras.
