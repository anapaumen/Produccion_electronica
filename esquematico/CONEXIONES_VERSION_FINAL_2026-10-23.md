# Conexiones — Versión final acordada (2026-10-23)

> ✅ **Confirmado por la usuaria (2026-10-23): su esquemático en Altium coincide con esta lista.**

> Lista de verificación de la PCB del robot con todos los cambios acordados aplicados sobre la v1 (`descripci_n_del_esquem_tico_electr_nico_2026-10-22_v1.md`). 🔧 = cambio respecto a la v1. *(opc.)* = opcional.
> Fuente de las decisiones: `ESTADO_ACTUAL.md` y `docs/revision_pcb/REDISENO_MINIMO_auditoria_5_agentes.md`.

## 1. Componentes

| Ref. | Componente | Parte / LCSC | Monta |
|---|---|---|---|
| U0 | ESP32-DevKitC 38 pines (headers hembra 2×1×19) | — | mano |
| U1 | DRV8825, motor Z (headers hembra 2×1×8) | — | mano |
| U2 | DRV8825, motor Y (headers hembra 2×1×8) | — | mano |
| U3 | ROB-14450 TB6612, garra (headers hembra 2×1×8) | — | mano |
| J1 | Bornera 2 pines, 12 V | Phoenix 1729128 | mano |
| J2 🔧 | Header hembra 1×6 2.54 mm (antes P3) | Sullins PPTC061LFBN-RC / Samtec SSW-106 | mano |
| P1, P2 | Header macho 1×4 2.54 mm | TSW-104-08-L-S | mano |
| D1 | Schottky 5 A 40 V | SS54FSH (o SS54 en SMC) | JLC |
| C1 🔧 | 470 µF 35 V electrolítico | C305383 | JLC |
| C2, C4 🔧 | 100 µF 35 V electrolítico | C82002 | JLC |
| C3, C5 🔧 | 100 nF 50 V X7R 0805 | C49678 | JLC |
| R1 | 10 kΩ 0805 (pull-up STBY_U3) | C17414 | JLC |
| R2 🔧 | 10 kΩ 0805 (pull-up EN_U1) | C17414 | JLC |
| R3, R4 🔧 | 10 kΩ 0805 (pull-ups del encoder) | C17414 | JLC |

Resistencias renumeradas por la usuaria: los pull-ups del encoder son R3 y R4 (no hay R5).

## 2. Redes de alimentación

- **`12V`:** J1 pin 1, D1 ánodo.
- **`12V VM`:** D1 cátodo, C1 (+), U1 pin 16, U2 pin 16, U3 pin 1, 🔧 C2 (+), C4 (+), C3, C5.
- **`3.3V`:** U0 pin 1, U3 pin 2, J2 pin 5, R1 pin 1, 🔧 R2 pin 2, R3 pin 1, R4 pin 1, U1 pins 5+6, U2 pins 5+6, U1 pin 4, U2 pin 4.
- **`GND`:** J1 pin 2, C1 (−), U0 pins 14/32/38, U1 pins 9/15, U2 pins 9/15, U3 pins 3/8/9, J2 pin 2, 🔧 C2 (−), C4 (−), C3, C5.

## 3. U0 — ESP32-DevKitC

| Pin | GPIO | Red |
|---|---|---|
| 1 | 3V3 | `3.3V` |
| 5 | IO34 | `Pin3 JGA` |
| 6 | IO35 | `Pin4 JGA` |
| 7 🔧 | IO32 | `STEP_U2` |
| 8 🔧 | IO33 | `EN_U1` |
| 9 | IO25 | `DIR_U1` |
| 10 | IO26 | `STEP_U1` |
| 11 | IO27 | `DIR_U2` |
| 12 🔧 | IO14 | Sin conectar (antes STEP_U2) |
| 14 | GND1 | `GND` |
| 23 | IO15 | `PWM JGA` |
| 24 | IO2 | `AI_2_U3` |
| 26 | IO4 | `AI_1_U3` |
| 32 | GND2 | `GND` |
| 38 | GND3 | `GND` |

Resto sin conectar (incluye EN pin 2, EXT_5V pin 19, IO0, IO12, RX/TX).

## 4. U1 — DRV8825, motor Z (base)

| Pin | Señal | Red |
|---|---|---|
| 1 🔧 | EN | `EN_U1` (IO33, R2 a 3.3V) |
| 2 | M0 | Sin conectar |
| 3 | M1 | Sin conectar |
| 4 🔧 | M2 | `3.3V` (1/16 de paso) |
| 5 🔧 | RST | `3.3V` (unido a pin 6) |
| 6 🔧 | SLP | `3.3V` (unido a pin 5) |
| 7 | STEP | `STEP_U1` (IO26) |
| 8 | DIR | `DIR_U1` (IO25) |
| 9 | GND | `GND` |
| 10 | FLT | Sin conectar |
| 11 | A2 | `Puerto2 U1` → P1 pin 3 |
| 12 | A1 | `Puerto1 U1` → P1 pin 4 |
| 13 | B1 | `Puerto3 U1` → P1 pin 2 |
| 14 | B2 | `Puerto4 U1` → P1 pin 1 |
| 15 | GND_MOT | `GND` (C2 −, C3) |
| 16 | VMOT | `12V VM` (C2 +, C3; < 1 cm) |

## 5. U2 — DRV8825, motor Y (brazo)

| Pin | Señal | Red |
|---|---|---|
| 1 | EN | Sin conectar (siempre habilitado) |
| 2 | M0 | Sin conectar |
| 3 | M1 | Sin conectar |
| 4 🔧 | M2 | `3.3V` (1/16 de paso) |
| 5 🔧 | RST | `3.3V` (unido a pin 6) |
| 6 🔧 | SLP | `3.3V` (unido a pin 5) |
| 7 🔧 | STEP | `STEP_U2` (IO32, U0 pin 7) |
| 8 | DIR | `DIR_U2` (IO27) |
| 9 | GND | `GND` |
| 10 | FLT | Sin conectar |
| 11 | A2 | `Puerto2 U2` → P2 pin 3 |
| 12 | A1 | `Puerto1 U2` → P2 pin 4 |
| 13 | B1 | `Puerto3 U2` → P2 pin 2 |
| 14 | B2 | `Puerto4 U2` → P2 pin 1 |
| 15 | GND_MOT | `GND` (C4 −, C5) |
| 16 | VMOT | `12V VM` (C4 +, C5; < 1 cm) |

## 6. U3 — TB6612, garra (sin cambios)

| Pin | Señal | Red |
|---|---|---|
| 1 | VM | `12V VM` |
| 2 | VCC | `3.3V` |
| 3, 8, 9 | GND | `GND` |
| 4 | A01 | `Puerto1 U3` → J2 pin 6 |
| 5 | A02 | `Puerto2 U3` → J2 pin 1 |
| 6, 7 | B02, B01 | Sin conectar |
| 10 | PWMB | Sin conectar |
| 11, 12 | BIN2, BIN1 | Sin conectar |
| 13 | STBY | `STBY U3` → R1 pin 2 |
| 14 | AI1 | `AI_1_U3` (IO4) |
| 15 | AI2 | `AI_2_U3` (IO2) |
| 16 | PWMA | `PWM JGA` (IO15) |

## 7. Conectores

**P1 — motor Z (macho 1×4):** 1 `Puerto4 U1` (B2), 2 `Puerto3 U1` (B1), 3 `Puerto2 U1` (A2), 4 `Puerto1 U1` (A1).
**P2 — motor Y (macho 1×4):** igual con U2.
**J2 🔧 — JGA + encoder (hembra 1×6, antes P3):**

| Pin | Red | Cable del motor |
|---|---|---|
| 1 | `Puerto2 U3` (A02) | M2 |
| 2 | `GND` | GND del encoder |
| 3 | `Pin4 JGA` → IO35 | C2 (canal B) |
| 4 | `Pin3 JGA` → IO34 | C1 (canal A) |
| 5 | `3.3V` | VCC del encoder |
| 6 | `Puerto1 U3` (A01) | M1 |

**J1 — 12 V:** pin 1 `12V` (+), pin 2 `GND` (−).

## 8. Pasivos

| Ref. | Pin 1 / (+) | Pin 2 / (−) | Ubicación |
|---|---|---|---|
| R1 | `3.3V` | `STBY U3` | — |
| R2 🔧 | `EN_U1` | `3.3V` | — |
| R3 🔧 | `3.3V` | `Pin3 JGA` | Cerca de J2 |
| R4 🔧 | `3.3V` | `Pin4 JGA` | Cerca de J2 |
| C1 | `12V VM` | `GND` | Junto a D1/J1 |
| C2 🔧 | U1 pin 16 | U1 pin 15 | < 1 cm de U1 |
| C4 🔧 | U2 pin 16 | U2 pin 15 | < 1 cm de U2 |
| C3 🔧 | U1 pin 16 | U1 pin 15 | Pegado a U1 |
| C5 🔧 | U2 pin 16 | U2 pin 15 | Pegado a U2 |
| D1 | Ánodo `12V` | Cátodo `12V VM` | Junto a J1 |

## 9. Cambios respecto a la v1

- RST + SLP de U1 y U2 → `3.3V`.
- M2 de U1 y U2 → `3.3V`.
- EN de U1 → IO33 (pin 8) + R2; EN de U2 sin conectar.
- STEP_U2 de IO14 (pin 12) a IO32 (pin 7).
- C2, C4 (100 µF) en VMOT de U1, U2.
- P3 → J2, header hembra 1×6, orden final: 1 M2, 2 GND, 3 C2 (IO35), 4 C1 (IO34), 5 3.3V, 6 M1. ⚠️ Antes de fabricar, confirmar con multímetro que en el cable real VCC del encoder cae en el pin 5 y GND en el pin 2; si no, intercambiar solo las redes de los pines 2 y 5.
- R3, R4 pull-ups del encoder.
- C1 → C305383, R1 → C17414 (catálogo JLC).
- C3, C5 (100 nF) en VMOT de U1, U2.
- C6 no se colocó.

Serigrafía: contorno y pin 1 de cada módulo; "+12V / GND" y "12 V MÁX" en J1; "P1 = Z BASE", "P2 = Y BRAZO"; nombres en J2 (`M2 GND B A 3V3 M1`); "+" en C1/C2/C4; cátodo en D1.

Firmware: STEP_U2 = GPIO32 (ya no GPIO14); EN_U1 = GPIO33 (activo en bajo); 1/16 de paso = 3200 pasos por vuelta del motor.
