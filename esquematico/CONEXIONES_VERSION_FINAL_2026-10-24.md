# Conexiones — Versión final acordada (2026-10-24)

> ✅ **Base:** `CONEXIONES_VERSION_FINAL_2026-10-23.md`, que la usuaria confirmó como idéntica a su Altium.
> 🆕 **Cambios del 2026-10-24**, confirmados por la usuaria durante el layout:
> 1. P1/P2: se intercambian los pines 3 y 4 para evitar un cruce de pistas.
> 2. U0: se intercambian IO15 e IO4 en la garra.
> 3. Las redes llevan nombre con etiqueta (`EN_U1`, `12V VM`…).
> 4. Designadores de los capacitores según el Altium real: C2/C3 son los 100 µF y C4/C5 los 100 nF.
> 5. C2/C3 pasan a ser 100 µF de 8 mm.
>
> 🔧 = cambio respecto a la v1. 🆕 = cambio respecto a la versión del 2026-10-23.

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
| C1 🔧 | 470 µF 35 V electrolítico Ø10 mm | C305383 (VT1V471M-CRG10) | JLC |
| C2, C3 🆕 | 100 µF electrolítico **Ø8 mm** (huella de 8 mm del Altium) | **C569485** (SUNCON 50CE100LX+P, 50 V). Alternativa: C3646856 | JLC |
| C4, C5 🆕 | 100 nF 50 V X7R 0805 | C49678 (YAGEO CC0805KRX7R9BB104) | JLC |
| R1 | 10 kΩ 0805 (pull-up STBY_U3) | C17414 | JLC |
| R2 🔧 | 10 kΩ 0805 (pull-up EN_U1) | C17414 | JLC |
| R3, R4 🔧 | 10 kΩ 0805 (pull-ups del encoder) | C17414 | JLC |

Los códigos LCSC se asignan en el BOM al subirlo a JLC. En Altium se quedan los componentes del Vault con sus huellas actuales.

## 2. Redes de alimentación

- **`12V`:** J1 pin 1, D1 ánodo.
- **`12V VM`** 🆕 (con etiqueta; antes NetC1_2): D1 cátodo, C1 (+), U1 pin 16, U2 pin 16, U3 pin 1, C2 (+), C3 (+), C4, C5.
- **`3.3V`:** U0 pin 1, U3 pin 2, J2 pin 5, R1 pin 1, R2 pin 2, R3 pin 1, R4 pin 1, U1 pins 4/5/6, U2 pins 4/5/6.
- **`GND`:** J1 pin 2, C1 (−), U0 pins 14/32/38, U1 pins 9/15, U2 pins 9/15, U3 pins 3/8/9, J2 pin 2, C2 (−), C3 (−), C4, C5.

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
| 12 🔧 | IO14 | Sin conectar |
| 14 | GND1 | `GND` |
| 23 🆕 | IO15 | `AI_1_U3` |
| 24 | IO2 | `AI_2_U3` |
| 26 🆕 | IO4 | `PWM JGA` |
| 32 | GND2 | `GND` |
| 38 | GND3 | `GND` |

Resto sin conectar (incluye EN pin 2, EXT_5V pin 19, IO0, IO12, RX/TX).

## 4. U1 — DRV8825, motor Z (base)

| Pin | Señal | Red |
|---|---|---|
| 1 🔧 | EN | `EN_U1` (IO33, R2 a 3.3V) 🆕 etiqueta de red (antes NetR2_1) |
| 2 | M0 | Sin conectar |
| 3 | M1 | Sin conectar |
| 4 🔧 | M2 | `3.3V` (1/16 de paso) |
| 5 🔧 | RST | `3.3V` (unido a pin 6) |
| 6 🔧 | SLP | `3.3V` (unido a pin 5) |
| 7 | STEP | `STEP_U1` (IO26) |
| 8 | DIR | `DIR_U1` (IO25) |
| 9 | GND | `GND` |
| 10 | FLT | Sin conectar |
| 11 | A2 | `Puerto2 U1` → P1 pin 4 🆕 |
| 12 | A1 | `Puerto1 U1` → P1 pin 3 🆕 |
| 13 | B1 | `Puerto3 U1` → P1 pin 2 |
| 14 | B2 | `Puerto4 U1` → P1 pin 1 |
| 15 | GND_MOT | `GND` (C2 −, C4) |
| 16 | VMOT | `12V VM` (C2 +, C4) |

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
| 11 | A2 | `Puerto2 U2` → P2 pin 4 🆕 |
| 12 | A1 | `Puerto1 U2` → P2 pin 3 🆕 |
| 13 | B1 | `Puerto3 U2` → P2 pin 2 |
| 14 | B2 | `Puerto4 U2` → P2 pin 1 |
| 15 | GND_MOT | `GND` (C3 −, C5) |
| 16 | VMOT | `12V VM` (C3 +, C5) |

## 6. U3 — TB6612, garra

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
| 14 | AI1 | `AI_1_U3` (**IO15**) 🆕 |
| 15 | AI2 | `AI_2_U3` (IO2) |
| 16 | PWMA | `PWM JGA` (**IO4**) 🆕 |

Al arrancar, IO15 queda en alto, IO2 en bajo e IO4 en bajo (PWM = 0), así que la garra arranca detenida.

## 7. Conectores

**P1 — motor Z (macho 1×4):** 🆕 1 `Puerto4 U1` (B2), 2 `Puerto3 U1` (B1), 3 `Puerto1 U1` (A1), 4 `Puerto2 U1` (A2).
**P2 — motor Y (macho 1×4):** igual con U2.
Con los pines 3 y 4 intercambiados, el motor solo gira en sentido contrario; se corrige en firmware (DIR invertido) o volteando el conector.

**J2 🔧 — JGA + encoder (hembra 1×6):**

| Pin | Red | Cable del motor |
|---|---|---|
| 1 | `Puerto2 U3` (A02) | M2 |
| 2 | `GND` | GND del encoder |
| 3 | `Pin4 JGA` → IO35 | C2 (canal B) |
| 4 | `Pin3 JGA` → IO34 | C1 (canal A) |
| 5 | `3.3V` | VCC del encoder |
| 6 | `Puerto1 U3` (A01) | M1 |

⚠️ Arma el cable por función con el multímetro: VCC del encoder → pin 5 y GND → pin 2.

**J1 — 12 V:** pin 1 `12V` (+), pin 2 `GND` (−).

## 8. Pasivos

| Ref. | Pin 1 / (+) | Pin 2 / (−) | Ubicación |
|---|---|---|---|
| R1 | `3.3V` | `STBY U3` | — |
| R2 | `EN_U1` | `3.3V` | — |
| R3 | `3.3V` | `Pin3 JGA` | Cerca de J2 |
| R4 | `3.3V` | `Pin4 JGA` | Cerca de J2 |
| C1 | `12V VM` | `GND` | Junto a D1/J1 |
| C2 🆕 (100 µF) | U1 pin 16 | U1 pin 15 | Junto a U1 |
| C4 🆕 (100 nF) | U1 pin 16 | U1 pin 15 | Pegado a U1 |
| C3 🆕 (100 µF) | U2 pin 16 | U2 pin 15 | Junto a U2 |
| C5 🆕 (100 nF) | U2 pin 16 | U2 pin 15 | Pegado a U2 |
| D1 | Ánodo `12V` | Cátodo `12V VM` | Junto a J1 |

## 9. Layout (decisiones del 2026-10-24)

- Sin recorte de cobre bajo la antena (decisión de la usuaria). Verificar el RSSI con la placa armada.
- Sin agujeros de montaje.
- Serigrafía en J1 y J2; P1/P2 sin etiqueta.
- Hay que quitar el punto de serigrafía de C1 que queda junto al pad de GND.

## 10. Firmware

`Z_STEP 26`, `Z_DIR 25`, `Z_EN 33` (activo en bajo), `Y_STEP 32`, `Y_DIR 27`, 🆕 `G_AIN1 15`, `G_AIN2 2`, 🆕 `G_PWM 4`, `ENC_A 34`, `ENC_B 35`. 1/16 de paso = 3200 pasos por vuelta.
