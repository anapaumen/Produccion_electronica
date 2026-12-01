# Veredicto conjunto, equipos A y B — Placa de control del robot (2026-10-22)

Fuentes leídas: esquemático actual (md), A1, A2, B1, B2, guía. Verificado en web: Pololu DRV8825 #2133, guía Espressif ESP32-DevKitC, guía SparkFun TB6612FNG, foros esp32.com sobre GPIO14. Sin confirmar: valor de la pull-down de STBY de la ROB-14450; orden de cables del JGA25-370.

## 1. VEREDICTO

**HAY PROBLEMAS ANTES DE FABRICAR.** Con la placa como está, los motores Z e Y nunca se moverían y el robot no enciende sin USB.

## 2. Problemas en los que coinciden

### CRÍTICO 1. Los DRV8825 (U1, U2) quedan dormidos para siempre
- Reset (pin 5) unido a Sleep (pin 6) sin ir a ningún voltaje. Pololu: SLEEP con pull-down interno 1 MΩ, RESET 100 kΩ; ambos deben ir a alto (2.2–5.25 V). El truco de unirlos sirve en el A4988 (trae pull-up en SLEEP), no en el DRV8825.
- **Cambio:** red U1 pin 5 + pin 6 → `3.3V`. Igual en U2.

### CRÍTICO 2. Sin alimentación sin USB
- U0 pin 19 (EXT_5V) sin conectar; ESP32, lógica de U3 y encoder dependen del 3V3 de la DevKitC.
- **Cambio:** buck 12→5 V ≥1 A (Pololu D24V10F5 o MP1584 a 5.0 V) desde `12V VM` → SS34 (ánodo buck, cátodo pin 19) → 10 µF + 100 nF junto al pin 19. Recomendado jumper para desconectar el buck al programar por USB (Espressif: una sola fuente a la vez).

### CRÍTICO condicional. Alimentación del encoder en P3 probablemente invertida
- Actual: P3-2 = 3.3V, P3-5 = GND. Orden supuesto del cable JGA: M1, GND, C1, C2, VCC, M2 (no confirmado; vendedores no coinciden).
- **Cambio:** leer la serigrafía del encoder real; si es M1-GND-C1-C2-VCC-M2, intercambiar P3-2 y P3-5. Revisar conector (el JGA suele traer PH2.0; TSW es 2.54 mm y sin llave).

### ALTO. Sin entradas para finales de carrera
- **Propuesta (debe aprobarla la usuaria):** P4 (Z): GND, HOME_Z → IO22 (pin 36), LIM2_Z → IO21 (pin 33). P5 (Y): GND, HOME_Y → IO23 (pin 37), LIM2_Y → IO19 (pin 31). Cada entrada: 10 kΩ a 3.3V, 1 kΩ en serie, 100 nF a GND. Interruptores NC a GND.

### MEDIO. STEP_U2 en GPIO14
- Pull-up interno débil (~45 kΩ) en arranque vs 100 kΩ del STEP → ~2.3 V, en el umbral (2.2 V) → posible paso.
- **Cambio:** 10 kΩ de `STEP_U2` a GND (→ ~0.55 V). Opcional en `STEP_U1`.

### MEDIO. Sin capacitor junto a cada DRV8825
- **Cambio:** 100 µF/35 V + 100 nF/50 V junto a U1 pin 16 y U2 pin 16.

### MEDIO. M0–M2 sueltos (paso completo fijo)
- **Cambio:** jumpers/puentes de M0–M2 a 3.3V en U1 y U2, abiertos por defecto.

### MEDIO. Encoder sin pull-ups
- **Cambio:** huellas de 10 kΩ de `Pin3 JGA` y `Pin4 JGA` a 3.3V, montar solo si hace falta.

### MEDIO. Sin fusible
- **Cambio:** fusible 3–5 A lento entre J1 pin 1 y ánodo de D1.

### MEDIO. FLT y EN sin conectar
- Disparo por sobrecorriente queda enclavado; se recupera con pulso en RESET o apagando 12 V (dato del datasheet de TI).
- **Propuesta (recomendado):** FLT U1 → IO16 (pin 27), FLT U2 → IO17 (pin 28) (válido en WROOM-32). Opcional: EN U1 → IO33 (pin 8) con 10 kΩ a 3.3V; EN U2 suelto.

### MEDIO / BAJO
- D1: 1–1.5 W a 2–3 A → ≥2 cm² de cobre por pad con vías.
- Garra: TB6612 1.2 A continuos/canal; dejar puentes para canal B en paralelo.
- Opcionales: TVS, paro de emergencia, VM_SENSE, LED de estado.

## 3. Desacuerdos y resolución

a) **Numeración de la fila derecha de U0:** Espressif numera cada fila por separado (J3-1 = GND lado antena … J3-19 = CLK lado USB). El esquemático usa la convención antihoraria de IC (20 = CLK … 38 = GND). Comprobado con "pin del esquemático = 39 − J3": 23 = IO15, 24 = IO2, 26 = IO4, 32 = GND, 38 = GND. El esquemático está bien. Riesgo: que la huella use otra numeración o quede espejada → verificar pad 20 abajo a la derecha (USB) y 38 arriba a la derecha (antena); imprimir 1:1; medir distancia entre filas (25.4 o 22.86 mm según clon).

b) **GPIO14:** MEDIO, se arregla con 10 kΩ a GND sin mover pines. Alternativa: mover STEP_U2 a IO32 (pin 7), solo si la usuaria aprueba.

c) **RST/SLP a 3.3V vs GPIO con resistencia a GND:** directo a 3.3V. Con GPIO + pull-down, cualquier reset/caída/carga de código duerme los drivers y el brazo Y puede caer. Costo: tras sobrecorriente hay que apagar 12 V. Mejora opcional: RST/SLP a un GPIO (p. ej. IO18, pin 30) con 10 kΩ **a 3.3V**.

d) **Encoder a 3.3 V vs 5 V:** dejar 3.3 V. GPIO34/35 no toleran 5 V. Probar en protoboard; solo si no da pulsos, pasar a 5 V con protección.

e) **Orden de P3:** CRÍTICO condicional.

f) **STBY de U3 con R1 10 kΩ:** muy probablemente bien (pull-down probable ~200 kΩ del chip → ~3.1 V); solo falla si fuera <24 kΩ. Medir.

g) **Otros:** EN de Z deshabilitado opcional; capacitores por driver imprescindibles; fuente ≥3 A (ideal 5 A); canal B en paralelo con puentes sin montar.

## 4. Propuesta final de placa "blindada"

**IMPRESCINDIBLES antes de fabricar**
1. RST+SLP de U1 y U2 → `3.3V`.
2. Buck 12→5 V ≥1 A desde `12V VM` → SS34 → U0 pin 19, con 10 µF + 100 nF y jumper.
3. Verificar orden del encoder del JGA real; si es M1-GND-C1-C2-VCC-M2, intercambiar P3-2 y P3-5. Confirmar conector.
4. P4 y P5 de finales de carrera: IO22, IO21, IO23, IO19 con 10 kΩ pull-up, 1 kΩ serie, 100 nF (pines propuestos, aprobar).
5. 10 kΩ de `STEP_U2` a GND (recomendable también en `STEP_U1`).
6. 100 µF/35 V + 100 nF junto a VMOT de U1 y U2.
7. Comprobar que la huella de U0 coincide con símbolo y con la DevKitC real (impresión 1:1).

**RECOMENDADOS**
- Jumpers M0–M2 a 3.3V en U1 y U2.
- Huellas de 10 kΩ a 3.3V en `Pin3 JGA` y `Pin4 JGA`.
- Fusible 3–5 A lento antes de D1.
- FLT U1 → IO16, FLT U2 → IO17 (propuesta).
- EN U1 → IO33 con 10 kΩ a 3.3V (propuesta, opcional).
- Cobre ≥2 cm² en D1; pistas de 12 V ≥2 mm; tierras en estrella; antena sin cobre debajo y lejos de cables de motor.
- Puentes sin montar para canal B en paralelo.

**NO hace falta cambiar:** GPIO2, GPIO4, GPIO15 en la TB6612; R1 a 3.3V en STBY; EN de U2 suelto; TB6612 a 3.3 V; canal B sin usar.

## 5. Lo que el esquemático actual hace bien

Respeta pines delicados (flash 6–11, GPIO12, GPIO0, UART0 libre); encoder en GPIO34/35 (solo entrada, uso ideal); STEP/DIR en pines limpios (25, 26, 27) salvo GPIO14; garra arranca detenida (AIN1 = AIN2 = bajo) sin interferir con la carga de código; TB6612 a 3.3 V lógica / 12 V motor; D1 bien orientado y C1 470 µF/35 V; tierra común con los tres GND de la ESP32; EN suelto = Y sujeto; bobinas en pares contiguos; numeración coherente por dentro.

## 6. Datos a confirmar o medir antes de fabricar

1. Encoder del JGA: orden impreso, funcionamiento a 3.3 V, pull-ups propias (medir resistencia C1–VCC apagado), conector (PH2.0 o 2.54 mm). Prueba en protoboard con la DevKitC contando pulsos en GPIO34/35.
2. Motor JGA: voltaje nominal y corriente de bloqueo (fuente con límite, bloqueo <1 s).
3. Fuente 12 V: corriente (≥3 A, ideal 5 A) y voltaje real (≤13.5 V para la TB6612).
4. DevKitC real: serigrafía vs Espressif, distancia entre filas, WROOM-32 (no WROVER), diodo en VBUS.
5. ROB-14450: STBY ≥2.3 V con R1 conectada.
6. Mecánica del eje Y: si el brazo cae desenergizado (freno, contrapeso o transmisión autobloqueante).
7. Homing: finales de carrera, cuántos por eje, tipo (NC recomendado).
8. 17HS4401: pares de bobina con multímetro.
9. DRV8825: Pololu originales o clones.
10. Al armar: VREF ~0.5 V para empezar (1 A/fase), ≤1.5 A sin disipador; un actuador a la vez.
