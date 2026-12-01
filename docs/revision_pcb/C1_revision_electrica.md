# Revisión C1 (equipo C) — Corrección eléctrica (2026-10-22)

Verificado en web: Pololu #2133; TI DRV8825 SLVSA73F (descripción detallada y niveles lógicos); guía SparkFun TB6612FNG; Pololu #713; extracto Toshiba TB6612FNG (DigiKey); guía Espressif DevKitC V4 y esp32.com (diodo VBUS); fichas JGA25-370.
Sin confirmar: encapsulado del SS54FSH (ficha: 5 A / 40 V / Vf 0.65 V); pull-down de STBY de la ROB-14450; orden de cables del JGA; tabla "at reset" de GPIO14 (de memoria).
Pinouts: U1/U2 coinciden con la carrier Pololu (antihorario); U3 con la ROB-14450; U0 con la regla "pin = 39 − J3". Pines propuestos por el veredicto bien numerados (IO16 = 27, IO17 = 28, IO18 = 30, IO19 = 31, IO21 = 33, IO22 = 36, IO23 = 37, IO32 = 7, IO33 = 8).

## 1. Afirmaciones incorrectas o no sustentadas

- **V-1 (veredicto §3c, RST/SLP a GPIO con 10 kΩ a 3.3V):** Pololu limita la pull-up externa de SLEEP a ≤4.7 kΩ (FAULT unido a SLEEP con 10 kΩ + 1.5 kΩ serie). Con 10 kΩ y falla activa: 3.3·11.5/21.5 ≈ 1.77 V < VIH 2.2 V → el driver se duerme, posible hipo, Y pierde par. **Usar 2.2 kΩ (≈2.77 V).** La conexión directa a 3.3 V es correcta.
- **V-2 (10 kΩ de STEP_U2 a GND → ~0.55 V):** TI: VIL máx 0.7 V. Pull-up interna de la ESP32 "45 kΩ típ." sin mínimo; con 30 kΩ → 0.77 V. **Usar 4.7 kΩ** (0.30–0.43 V). Si GPIO14 se manejara activamente en arranque, solo sirve mover STEP_U2 a IO32 (aprobación de la usuaria).
- **V-3 (intercambiar P3-2 y P3-5):** incompleto y peligroso: las fuentes ni siquiera coinciden en dónde van los cables del motor (Pololu: M1, M2, VCC, A, B, GND). Si el orden es otro, el PWM de 12 V entra a GPIO34/35 o al 3V3 → destruye la ESP32. **Mapear los 6 hilos con multímetro + serigrafía y rehacer P3 completo.**
- **V-4 (B1: "ROB-14450 VM máx 15 V"):** 15 V es máximo absoluto; operación 2.2/2.5–13.5 V (SparkFun), 4.5–13.5 V (Pololu #713).
- **V-5 (B1: basta con SLEEP en bajo al arrancar; RESET+SLEEP a GPIO con 10 kΩ a GND):** desenergiza Y en cada reset → el brazo cae (guía §271). El veredicto ya lo corrigió.
- **V-6 (B1: OCP solo se recupera cortando VMOT):** TI: "until either nRESET pin is applied, or VM is removed and reapplied". Con RST fijo, en la práctica solo VM.
- **V-7 (A2: margen del AMS1117 de 1.35 V suficiente):** optimista; dropout 1.0–1.3 V; buck ±4 % y SS34 ~0.4–0.45 V → 4.35–4.6 V en el pin 19; margen 0–0.3 V en picos de TX.
- **V-8 (A2: Toshiba permite paralelo ~2.4 A):** lo dice Pololu #713 ("2 A continuous"), no el extracto de Toshiba. Contar con ~2 A.
- **V-9 (A1: TVS SMBJ12A protege al TB6612):** clamp ~19.9 V > 15 V absolutos; no lo protege.
- **V-10 (A1: GPIO5/GPIO14 emiten PWM/alto en arranque):** no lo documenta Espressif; viene de tutoriales.
- **V-11 (B1: numeración antihoraria "coherente con el estándar"):** imprecisa; Espressif numera cada fila por separado. B2 y el veredicto lo explican bien.

Sin errores en: valores Pololu (SLEEP 1 MΩ, RESET/EN/STEP/DIR/M0–M2 100 kΩ, FAULT 1.5 kΩ + 10 kΩ a SLP, VMOT 8.2–45 V, ≥47 µF, I = 2·VREF, ~1.5 A sin disipador); truco del A4988; pull-down 200 kΩ del TB6612 en IN/STBY; cuenta de STBY (R_pd ≥ 23.3 kΩ); tabla M2M1M0; GPIO16/17 solo WROOM/SOLO; GPIO34/35 no toleran 5 V.

## 2. Problemas eléctricos que nadie detectó

- **N-A. En la garra, el bloqueo es la condición normal de trabajo.** TB6612 sin límite de corriente (1.2 A prom / 3.2 A pico por canal, Toshiba; 1 A continuo, Pololu). Asegurar corriente de bloqueo × PWM de apriete ≤ ~1 A/canal, o paralelar canal B, o limitar la duración del apriete por firmware.
- **N-B. P3 sin llave:** AO1 (P3-1) junto a 3V3 (P3-2) y AO2 (P3-6) junto a GND (P3-5). Un desfase de un pin mete el PWM de 12 V al 3V3. Conector con llave o separar pines de motor de los de alimentación del encoder: **imprescindible**.
- **N-C. Módulos insertados al revés:** un DRV8825 girado pone 12 V en EN (máx 7 V) → destrucción. Serigrafía de orientación (pin 1, contorno, "VMOT") en U1, U2, U3: **imprescindible**.
- **N-D. U3 pines 11 (BIN2) y 12 (BIN1) no aparecen en el md:** confirmar que están sin conectar.
- **N-E. Sin capacitor local en VM de U3:** 47–100 µF/25–35 V + 100 nF junto al pin 1 de U3.
- **N-F. Pin EN de la ESP32 sin capacitor:** huella opcional de 1 µF de EN a GND (clones no arrancan con rampas lentas del buck).
- **N-G. Buck ajustable mal ajustado:** hasta ~12 V al pin 19 y por VBUS al USB del PC; el SS34 no protege contra sobretensión.
- **N-H. Disipación de D1 con encapsulado sin confirmar:** si es SMAF/SOD-123 (Rθja 75–100 °C/W), 1–1.5 W en picos lo calienta mucho; promedio ~0.45 W aceptable. Confirmar; si los picos se sostienen, SS54 en SMC o P-MOSFET.
- **N-I. Fuente no regulada:** un adaptador de transformador sin carga puede dar 14–17 V > 15 V del TB6612. Exigir fuente conmutada regulada.

## 3. Cambios del veredicto que pueden introducir problemas

- **N-1. Caída del SS34 sobre el LDO:** buck a ~5.2 V (fijo o ajustado y fijado) → ~4.8 V en pin 19, por debajo de los 5.0 V del USB. Verificar ≥4.5 V en pin 19 transmitiendo ESP-NOW. Alternativa: diodo ideal con P-MOSFET.
- **N-2. USB + buck y jumper:** con SS34 y buck − Vf < VBUS, la conexión simultánea es segura; el jumper deja de ser necesario y añade un modo de falla (si queda abierto, no arranca sin USB). Jumper opcional; si el buck es ajustable, TVS/zener de 5.6 V en pin 19 o medir antes de conectar. Nunca ajustar por encima de ~5.3 V.
- **N-3.** RST/SLP con GPIO: pull-up 2.2 kΩ, no 10 kΩ.
- **N-4.** STEP_U2: 4.7 kΩ, no 10 kΩ.
- **N-5. Puentes del canal B en paralelo:** unir salidas sin unir entradas (BIN con pull-down = freno en corto) cortocircuita salidas y destruye el TB6612. Diseñar como un solo juego indivisible ("TODOS o NINGUNO"), entradas unidas primero.
- **N-6.** Pull-downs externas en PWMA (GPIO15) silenciarían el log de arranque; el veredicto no las propone, bien.
- **N-7. Fusible vs arranque de capacitores:** ~0.8 mF en caliente → I²t ≈ 0.3–0.6 A²s. Especificar lento, I²t ≥ 5 A²s, 4–5 A; no un SMD rápido de 3 A.
- **N-8.** Si el encoder pasa a 5 V push-pull, las pull-ups a 3.3 V no bastan: diodo serie (BAT54) o divisor.

Sin problema: RST/SLP directo a 3.3 V (0.29 mA con FAULT activo; 3.3 V dentro de 7 V máx sin VMOT); FLT a IO16/IO17; EN U1 → IO33 con 10 kΩ (3.0 V); finales con 10 kΩ / 1 kΩ / 100 nF; jumpers M0–M2 a 3.3 V; STBY con R1 (3.14 V contra 200 kΩ, si la placa no añade otra pull-down).

## 4. ¿De acuerdo con "HAY PROBLEMAS ANTES DE FABRICAR"?

**Sí.** DRV8825 dormidos (TI + Pololu), sin alimentación sin USB, y riesgo de destrucción por P3 sin confirmar en conector sin llave junto a pines de motor. Los finales de carrera son requisito funcional, caro de añadir después.

## 5. IMPRESCINDIBLES corregidos (eléctrico)

1. RST + SLP de U1 y U2 directo a 3.3V (si algún día a GPIO, pull-up ≤2.2 kΩ).
2. Buck 12→5 V ≥1 A desde `12V VM`, ~5.2 V (o fijo) → SS34 → pin 19, con 10 µF + 100 nF. Verificar ≥4.5 V transmitiendo y nunca >5.3 V. Jumper opcional.
3. P3: mapear los 6 hilos del JGA real y rehacer P3 completo; conector con llave (PH2.0/JST-XH) o separar pines de motor de 3V3; 100 nF en VCC del encoder.
4. 100 µF/35 V low-ESR + 100 nF/50 V a ≤10 mm de VMOT de U1 y U2; 47–100 µF + 100 nF junto a VM de U3.
5. STEP_U2 (GPIO14): 4.7 kΩ a GND, o mover a IO32 (aprobación).
6. Huella de U0 verificada (1:1, pad 20 = CLK lado USB, pad 38 = GND lado antena, distancia entre filas).
7. Serigrafía de orientación y pin 1 en U1, U2, U3 con "VMOT"/"VM".
8. Fusible lento 4–5 A (I²t ≥ 5 A²s) entre J1-1 y ánodo de D1; confirmar encapsulado del SS54FSH, ≥2 cm² de cobre con vías por pad.
9. P4/P5 de finales de carrera (10 kΩ, 1 kΩ, 100 nF, NC a GND) en IO22/IO21/IO23/IO19 (aprobación).
10. Confirmar antes de enrutar: voltaje y corriente de bloqueo del JGA vs ~1 A/canal × PWM (si no alcanza, paralelo del canal B imprescindible como juego indivisible); fuente conmutada regulada 12 V (≤13.5 V, ≥3 A); pines 11/12 de U3 sin conectar.

Recomendados: M0–M2 con jumpers; huellas de pull-up del encoder; FLT a IO16/IO17; EN U1 → IO33 con 10 kΩ; huella de 1 µF en EN de la ESP32; tierras en estrella y antena despejada; TVS opcional (no protege al TB6612).
