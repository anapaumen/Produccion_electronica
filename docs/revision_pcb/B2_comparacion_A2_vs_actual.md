# Ingeniero B2 — Comparación del diseño A2 contra el esquemático actual (2026-10-22)

Material: esquemático md (sin imagen ni _v1), diseño A2, guía, Pololu DRV8825 #2133, guía de conexión SparkFun TB6612FNG / ROB-14450, hilos de esp32.com sobre GPIO14, fichas de vendedores del JGA25-370. No se pudo leer el PDF del esquemático de la ROB-14450 → valor de la pull-down de STBY sin confirmar.

Numeración de U0: fila izquierda (1–19) coincide con el estándar. Fila derecha numerada al revés que el estándar de Espressif (estándar 20 = GND … 38 = CLK; esquemático 20 = CLK … 38 = GND, antihorario como un IC), pero coherente por dentro: 23 = IO15, 24 = IO2, 26 = IO4, 32 y 38 = GND en su posición física correcta. DRV8825/TB6612 también antihorarios y coherentes con la serigrafía.

## 1. Tabla de diferencias

| Elemento | Diseño A2 | Esquemático actual | ¿Problema? | Gravedad |
|---|---|---|---|---|
| RST y SLP de U1/U2 | Directo a 3V3 | Pin 5 unido al 6, sin nivel alto | Sí: SLEEP 1 MΩ y RESET 100 kΩ a GND internos; "both SLEEP and RESET must be driven high". Drivers siempre dormidos: Z e Y nunca se mueven ni sostienen el brazo | **CRÍTICO** |
| Lógica sin USB | Buck 12→5 V + diodo → pin 19 | EXT_5V sin conectar | Sí: sin USB tampoco tienen energía VCC del TB6612 ni el encoder | **CRÍTICO** (montaje final) |
| Orden de P3 | 1 M1, 2 GND, 3 C1, 4 C2, 5 VCC, 6 M2 | 1 M1, 2 3.3V, 3 C1, 4 C2, 5 GND, 6 M2 | Probable: orden común del JGA es M1-GND-C1-C2-VCC-M2 → Hall con alimentación invertida, puede cargar 3V3 y reiniciar la ESP32. Fuentes no coinciden: leer serigrafía del motor real | **CRÍTICO** si el cable sigue ese orden |
| Finales de carrera | P4/P5 con 4 NC, pull-up, RC | No hay | Sí: incumple homing/límites | **ALTO** |
| EN de U1 (Z) | GPIO25 + 10k pull-up | Flotante (habilitado) | No impide funcionar; no se puede liberar Z | MEDIO |
| EN de U2 (Y) | GPIO13 + JP3 "HOLD" | Flotante (habilitado) | No: equivale a HOLD, conviene para que Y no caiga | — |
| M0–M2 | Jumpers, 1/16 | Flotantes = paso completo | Más vibración | MEDIO |
| STEP_U2 en GPIO14 | Evitado | GPIO14 | Espressif no documenta PWM en arranque; posible pull-up débil en reset → 1 paso por reset | BAJO–MEDIO (10k a GND) |
| Pull-downs en STEP | 100 Ω + 10k | Solo 100k interna | Ver arriba | BAJO |
| STBY de U3 | GPIO19 + pull-down | R1 10k a 3V3 | Firmware no puede poner standby; arranque en stop OK. Verificar pull-down de STBY de la placa | MEDIO |
| Canales TB6612 | A+B en paralelo (~2.4 A) | Solo canal A (1.2 A / 3.2 A pico) | Depende de corriente de bloqueo del JGA | MEDIO |
| Pull-ups encoder | 4.7k + 1 nF + BAT54 | Directo | Si el Hall es colector abierto sin resistencias, flotan; no afecta v1 | MEDIO |
| Desacoplo VMOT | 100 µF + 100 nF por driver | Solo C1 470 µF | Pololu ≥47 µF cerca; depende del trazado | MEDIO |
| Fusible | F1 5 A | No | Sin protección de corto | BAJO–MEDIO |
| D1 | SS54 + ≥2 cm² cobre | SS54FSH | >1 W a 2–3 A; confirmar encapsulado/cobre | BAJO |
| FLT, VM_SENSE, paro, TVS, LED, JP2, PTC | Incluidos | No | Mejoras | BAJO |
| UART0 / GPIO12 / flash / GPIO0 | OK | OK | — | — |

## 2. Errores reales del esquemático actual

1. **RST + SLP flotantes en U1/U2 (CRÍTICO).** Solución: red RST/SLP a 3V3. Con SLP en bajo, el pull-up de 10k de FLT tampoco funciona.
2. **Sin alimentación de la ESP32 sin USB (CRÍTICO, montaje final).** Buck 12→5 V ≥1 A + diodo en serie (SS34) al pin 19. Espressif: una sola fuente a la vez (USB o 5V); verificar diodo VBUS del clon.
3. **Polaridad de la alimentación del encoder en P3 (CRÍTICO condicional).** Leer serigrafía del encoder real; si es M1-GND-C1-C2-VCC-M2, intercambiar pines 2 y 5 de P3. TSW sin llave también puede insertarse girado.
4. **Sin entradas para finales de carrera (ALTO).** Libres: IO32, IO33, IO13, IO16–19, IO21–23, IO36, IO39. Mínimo un home por eje, NC, pull-up externa.
5. **Pull-down de STBY de la ROB-14450 vs R1 10k (verificar, posible CRÍTICO funcional).** SparkFun confirma que STBY "has a pulldown resistor" sin valor. VIH ≥ 0.7·VCC = 2.31 V → con R1 10k se cumple solo si la pull-down es ≥ ~24k. Medir; si es 10k, usar R1 de 1–2.2k o 3V3 directo.
6. **Un paso de Y por reset (BAJO–MEDIO).** 10k a GND en STEP_U1 y STEP_U2.
7. **Encoder sin pull-ups (MEDIO).** Huellas de 10k a 3V3.
8. **Desacoplo de VMOT (MEDIO, trazado).** 47–100 µF + 100 nF por driver y en U3 si C1 está lejos.
9. **Corriente de la garra (MEDIO).** Dejar pads para canal B en paralelo.
10. **Montaje:** Vref ≤1.5 A/fase sin disipador.

Correcto: D1 bien orientado, C1 de 35 V; VCC del TB6612 a 3.3 V, VM a 12 V; pares de bobina adyacentes; GPIO2/GPIO15 inocuos con las pull-downs del TB6612; GND común; UART0 libre; BIN1/BIN2 sin conectar con pull-down interna.

## 3. Dónde A2 exagera y el actual está bien

- EN de Y flotante = HOLD; JP3 opcional.
- Encoder a 3.3 V: si funciona a 3.3 V, lo actual es más simple y seguro; BAT54/5 V/PTC sobran.
- GPIO14 "PWM en arranque": no documentado; se resuelve con pull-down.
- Paro de 2 polos, J2, P6, JP2, TVS, VM_SENSE, nFAULT, LED, PTC: mejoras. TVS a ~21 V no protege al TB6612.
- Pull-downs externas en IN1/IN2/PWM: sobran (internas ~200k).
- Numeración 20–38 distinta: asegurar que símbolo y huella coincidan.
- Orden de P1/P2: solo invierte sentido.
- "Z deshabilitado al arrancar": el requisito es no moverse, no estar desenergizado.

## 4. Veredicto preliminar: HAY PROBLEMAS ANTES DE FABRICAR

Obligatorios:
1. RST/SLP de U1 y U2 a 3V3.
2. Buck 12→5 V ≥1 A + diodo (SS34) al pin 19.
3. Verificar orden del encoder del JGA real; si es M1-GND-C1-C2-VCC-M2, intercambiar pines 2 y 5 de P3.
4. Conectores para finales de carrera de Z e Y (mínimo home por eje, NC, pull-up externa, 100 nF).
5. Comprobar que la huella de U0 use la misma numeración que el símbolo (fila derecha 20 = CLK … 38 = GND).
6. Medir la pull-down de STBY de la ROB-14450 y ajustar R1 si queda <2.31 V.

Recomendados: 10k a GND en STEP; M0–M2 a 3V3 o jumpers; 47–100 µF + 100 nF por driver; fusible 3–5 A; huellas de pull-up en GPIO34/35; STBY y EN de U1 a GPIO; pads para canal B en paralelo; cobre en D1.

Pendientes que pueden cambiar el veredicto: voltaje y corriente de bloqueo del JGA, corriente de la fuente (≥3–5 A), diodo VBUS del clon.
