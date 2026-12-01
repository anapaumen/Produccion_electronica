# Informe final — Revisión de la PCB del robot por 3 equipos de agentes

> **Decisiones posteriores de la usuaria (2026-10-23) que reemplazan partes de este informe** (ver `ESTADO_ACTUAL.md`):
> - Punto 2 (buck 12→5 V): **no se agrega**; la ESP32 se alimenta por USB desde la computadora.
> - Punto 4 (finales de carrera): **no se usan**; el cero se fija por comando.
> - Punto 8 (fusible): **no se pone**; fuente con protección contra cortocircuito.
> - EN del motor Y: sin conectar (confirmado). EN del motor Z: IO33 con 10 kΩ a 3.3V (aplicado).
> - Se mantienen: RST+SLP a 3.3V, C2/C4 de 100 µF, R3 de 4.7 kΩ en STEP_U2, verificación de P3 y de la huella de U0.

**Fecha:** 2026-10-22
**Placa revisada:** `esquematico/descripci_n_del_esquem_tico_electr_nico.md` (versión vigente en esa fecha).

## Cómo se hizo

| Equipo | Agentes | Qué hicieron | Archivo |
|---|---|---|---|
| A — Diseño desde cero | A1, A2 | Cada uno diseñó la placa "blindada" sin ver el esquemático, solo con la lista de componentes y la guía | `A1_diseno_desde_cero.md`, `A2_diseno_desde_cero.md` |
| B — Comparación | B1, B2 | Cada uno comparó un diseño contra el esquemático actual | `B1_comparacion_A1_vs_actual.md`, `B2_comparacion_A2_vs_actual.md` |
| A + B | Coordinador | Veredicto conjunto de los cuatro | `V_veredicto_conjunto_AB.md` |
| C — Revisión minuciosa | C1 (eléctrica), C2 (ESP32 y seguridad) | Revisaron todo contra datasheets | `C1_revision_electrica.md`, `C2_revision_esp32_seguridad.md` |

## VEREDICTO FINAL

**HAY PROBLEMAS ANTES DE FABRICAR.** Los 7 agentes coinciden.

Tal como está la placa:
1. **Los motores Z e Y nunca se moverían.**
2. **El robot no enciende sin el cable USB.**
3. **No hay dónde conectar finales de carrera.**

---

## Cambios IMPRESCINDIBLES antes de fabricar

Consolidado de las tres revisiones; donde C1 o C2 corrigieron al veredicto, manda la corrección.

| # | Cambio | Por qué | Detalle exacto |
|---|---|---|---|
| 1 | **RST + SLP de U1 y U2 a `3.3V`** | En el DRV8825, SLEEP tiene pull-down de 1 MΩ y RESET de 100 kΩ. Unidos y sin voltaje, los drivers duermen siempre. (El truco de unirlos solo funciona en el A4988.) | Unir la red pin 5 + pin 6 de U1 a `3.3V`; igual en U2. Directo, sin resistencia. Si algún día se lleva a un GPIO: pull-up **≤ 2.2 kΩ** a 3.3V (no 10 kΩ), nunca pull-down. |
| 2 | **Alimentación de la ESP32 desde los 12 V** | EXT_5V (pin 19) sin conectar: sin USB no arranca nada. | Buck 12→5 V ≥ 1 A (p. ej. Pololu D24V10F5 o MP1584) desde `12V VM` → diodo SS34 (ánodo al buck, cátodo al pin 19) → 10 µF + 100 nF junto al pin 19. **Sin jumper** (o puente cerrado y rotulado): si queda abierto, el robot no arranca y el eje Y se suelta. Voltaje del buck: 5.0 V; 5.2 V solo si la DevKitC trae diodo en VBUS. Medir ≥ 4.5 V en el pin 19 con ESP-NOW transmitiendo. |
| 3 | **P3: mapear los 6 cables del JGA real y rehacer P3 completo** | Las fuentes no coinciden en el orden del cable. Si está mal, el PWM de 12 V puede entrar al 3V3 o a GPIO34/35 y destruir la ESP32. | Con multímetro y la serigrafía del encoder, identificar M1, M2, VCC, GND, A, B. Rehacer P3 según eso (no solo intercambiar 2 y 5). **Conector con llave** (PH2.0 o JST-XH según el cable) o, como mínimo, que los pines de motor no queden junto a 3V3. 100 nF en VCC del encoder. |
| 4 | **Finales de carrera P4 (Z) y P5 (Y)** | La guía exige homing y límites; sin conectores habría que soldar cables al aire. | **Propuesta a aprobar:** HOME_Z → IO22 (pin 36), LIM2_Z → IO21 (pin 33), HOME_Y → IO23 (pin 37), LIM2_Y → IO19 (pin 31). Cada entrada: 10 kΩ a 3.3V, 1 kΩ en serie, 100 nF a GND. Interruptores NC a GND (cable roto = límite tocado). No usar IO36/39. |
| 5 | **STEP_U2 (GPIO14): 4.7 kΩ a GND** | GPIO14 tiene pull-up interna en el arranque. Una vez corregido el punto 1, U2 está despierto en cada reinicio y el eje Y podría dar pasos solo. 10 kΩ no da margen suficiente. | 4.7 kΩ de `STEP_U2` a GND. **Alternativa** (aprobar): mover STEP_U2 a IO32 (pin 7). Opcional 4.7 kΩ en `STEP_U1`. |
| 6 | **EN de U1 (eje Z) a un GPIO con pull-up** | Con el punto 1, al encender el motor se energiza y salta hasta ±2 pasos. Con EN en alto por hardware, Z arranca apagado hasta que el firmware lo arme. | **Propuesta a aprobar:** EN_U1 → IO33 (pin 8) con 10 kΩ a 3.3V. EN_U2 (eje Y) se queda suelto = energizado, para que el brazo no caiga (ver decisión pendiente abajo). |
| 7 | **Capacitores junto a cada driver** | Pololu: sin ≥ 47 µF cerca de VMOT, los picos de voltaje pueden destruir el DRV8825. | 100 µF/35 V low-ESR + 100 nF/50 V a ≤ 10 mm del pin 16 de U1 y de U2. 47–100 µF + 100 nF junto al pin 1 (VM) de U3. |
| 8 | **Fusible de acción lenta** | La placa no tiene protección contra cortocircuito. | 4–5 A, time-lag (I²t ≥ 5 A²s), entre J1-1 y el ánodo de D1. No usar un fusible SMD rápido de 3 A: se fundiría al conectar por la carga de los capacitores. |
| 9 | **Serigrafía de orientación en U1, U2 y U3** | Un módulo insertado girado pone 12 V en pines lógicos y se destruye. | Marca de pin 1, contorno y texto "VMOT"/"VM". |
| 10 | **Huella de la ESP32 verificada** | Si la huella no coincide con el símbolo, se cruzan GND, 3V3 y señales. | Pad 1 = 3V3 (arriba izquierda, antena), pad 20 = CLK (abajo derecha, USB), pad 38 = GND (arriba derecha). Imprimir 1:1 y poner la DevKitC real encima; medir distancia entre filas (25.4 o 22.86 mm según el clon). Confirmar módulo WROOM-32 (no WROVER). |
| 11 | **Cobre para D1** | El SS54FSH puede disipar 1–1.5 W en picos. | ≥ 2 cm² de cobre por pad con vías. Confirmar el encapsulado real. |

## RECOMENDADOS (baratos y difíciles de agregar después)

- **FLT de U1 → IO16 (pin 27), FLT de U2 → IO17 (pin 28)** (propuesta). Es la única forma de que el firmware sepa que el eje Y perdió fuerza por sobrecorriente.
- **Jumpers de M0, M1, M2 a 3.3V** en U1 y U2, abiertos por defecto, para elegir el microstepping al probar.
- **Huellas de 10 kΩ a 3.3V** en `Pin3 JGA` y `Pin4 JGA`, sin montar; se montan solo si el encoder no trae pull-ups.
- **Huella de 1 µF de EN (pin 2) de la ESP32 a GND**, sin montar (algunos clones no arrancan con un buck de rampa lenta).
- **Puentes para el canal B del TB6612 en paralelo**, diseñados como un solo juego "TODOS o NINGUNO" (entradas y salidas juntas). Si se unen solo las salidas, el TB6612 se destruye.
- Tierras en estrella, pistas de 12 V ≥ 2 mm, antena de la ESP32 sin cobre debajo y lejos de los cables de motor.

## Lo que NO hay que cambiar

- GPIO2 (AIN2), GPIO4 (AIN1) y GPIO15 (PWMA) en la garra: son pines de arranque, pero con las pull-downs internas de 200 kΩ del TB6612 la garra arranca en STOP y la carga de código funciona.
- R1 a 3.3V en STBY (da ≥ 3.0 V contra la pull-down interna de 200 kΩ).
- TB6612 con lógica a 3.3 V; canal B sin usar; EN de U2 suelto.
- Encoder alimentado a 3.3 V (GPIO34/35 no toleran 5 V).
- La numeración de pines del esquemático: es la convención antihoraria de los circuitos integrados y está bien.

## Decisión pendiente de la usuaria: el eje Y

Con los cambios, el motor Y queda **siempre energizado** para sostener el brazo. Eso tiene dos consecuencias:
- Al encender, el motor Y puede dar un pequeño salto (hasta ±2 pasos del motor) mientras se alinea.
- Si se corta la corriente, falla el 3.3 V o el driver entra en protección por sobrecorriente, **el brazo puede caer**.

La solución completa es **mecánica**: una transmisión que no se mueva sola (tornillo sinfín o husillo), un freno o un contrapeso. Hay que revisar si el brazo cae cuando el motor está apagado.

## Datos a confirmar o medir antes de fabricar

1. **Encoder del JGA:** orden de los 6 cables, si funciona a 3.3 V, si trae pull-ups, tipo de conector. Prueba en protoboard con la DevKitC.
2. **Motor JGA:** voltaje nominal y corriente cuando se traba. En la garra trabarse es lo normal (aprieta el objeto), y el TB6612 aguanta ~1 A continuo por canal. Si no alcanza, el canal B en paralelo pasa a ser imprescindible.
3. **Fuente de 12 V:** conmutada y regulada (no de transformador), ≥ 3 A (ideal 5 A), voltaje real ≤ 13.5 V.
4. **DevKitC real:** serigrafía, distancia entre filas, WROOM-32, si trae diodo en VBUS. Probar 10 arranques en frío solo con 12 V.
5. **ROB-14450:** que STBY marque ≥ 2.3 V con R1; que los pines 11 y 12 (BIN2, BIN1) estén sin conectar.
6. **Mecánica del eje Y:** si el brazo cae desenergizado.
7. **Homing:** cuántos finales de carrera por eje y de qué tipo (NC recomendado).
8. **DRV8825:** Pololu originales o clones.

## Notas para el firmware (no cambian la placa)

- **Secuencia anti-glitch** en Arduino-ESP32 3.x para EN, RST/SLP y STEP: `pinMode(p, INPUT)` → `digitalWrite(p, nivel_seguro)` → `pinMode(p, OUTPUT)`. Sin esto, `pinMode(OUTPUT)` saca un 0 breve.
- AIN1/AIN2 en bajo **antes** de configurar el PWM de la garra.
- Activar el watchdog: un reset deja la garra en STOP.
- Nunca armar ni hacer homing automáticamente al arrancar.
- Leer los finales de carrera por sondeo con antirrebote.
- IO21/22 son el I2C por defecto e IO18/19/23 el SPI por defecto: no llamar `Wire.begin()` ni `SPI.begin()` si se usan como finales de carrera.

## Errores corregidos en el camino

- **El análisis previo de Claude** (en la conversación) decía que RST unido a SLP "estaba bien porque el módulo de Pololu tiene pull-up en SLP". Era falso: eso es del A4988. En el DRV8825 SLEEP tiene pull-down.
- El veredicto proponía 10 kΩ en STEP_U2 y en RST/SLP con GPIO; C1 y C2 lo corrigieron a 4.7 kΩ y 2.2 kΩ respectivamente.
- Varias afirmaciones de A1/A2 ("GPIO14 emite PWM al arrancar", "Toshiba permite paralelo a 2.4 A", "TVS protege al TB6612") no estaban sustentadas; el detalle está en C1 y C2.
