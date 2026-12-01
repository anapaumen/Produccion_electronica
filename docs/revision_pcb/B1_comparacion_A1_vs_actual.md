# Ingeniero B1 — Comparación del diseño A1 contra el esquemático actual (2026-10-22)

**Veredicto: HAY PROBLEMAS ANTES DE FABRICAR.** Dos son de "no funciona" (los DRV8825 quedan dormidos para siempre; no hay alimentación sin USB) y uno incumple un requisito explícito (no hay entradas para finales de carrera).

Fuentes: esquemático actual (md), diseño A1, guía del proyecto.
- [V] verificado en la web: Pololu DRV8825 (pololu.com/product/2133): SLEEP pull-down interno 1 MΩ; RESET y ENBL pull-down 100 kΩ; SLEEP y RESET deben ir a alto para habilitar; FAULT unido a SLEEP con 10 kΩ; M0–M2 pull-down 100 kΩ (sueltos = paso completo); ≥47 µF cerca de VMOT; ~1.5 A/fase sin disipador; I = 2·VREF. SparkFun ROB-14450: VM máx 15 V, VCC 2.7–5.5 V, 1.2 A promedio / 3.2 A pico por canal, STBY en alto para funcionar.
- [M] de memoria: tabla "At reset" del ESP32, pinout físico de la ROB-14450, orden de cables del JGA25-370.

Numeración del esquemático: antihoraria (J2: 1 = 3V3 … 19 = 5V; J3: 20 = CLK abajo … 38 = GND arriba), coherente con la DevKitC estándar. A1 numera J3 de arriba hacia abajo: los números no coinciden entre documentos pero ninguno está mal.

## 1. Tabla de diferencias

| Elemento | Diseño A1 | Esquemático actual | ¿Problema? | Gravedad |
|---|---|---|---|---|
| RESET y SLEEP de U1/U2 | DRV_WAKE en GPIO23 con 10 kΩ a GND | Pin 5 unido al 6 y nada más; FLT sin conectar | Sí: SLEEP solo tiene su pull-down de 1 MΩ → drivers dormidos, Z e Y nunca se mueven | **CRÍTICO** |
| Alimentación sin USB | Buck 12→5 V → D2 → pin 19 | EXT_5V sin conectar | Sí: sin USB no arranca nada | **CRÍTICO** (montaje final) |
| Finales de carrera / homing | P4/P5 NC con 10 kΩ, 100 nF, 1 kΩ | No hay | Sí: incumple requisito | **ALTO** |
| EN de U1/U2 | GPIO13/25 con 10 kΩ a 3V3 | Sin conectar (siempre habilitados) | Parcial: no se desenergiza Z | MEDIO |
| M0–M2 | Fijos en 1/8 | Sin conectar (paso completo) | Funciona con más vibración | MEDIO |
| FLT | GPIO17/16 | Sin conectar | Sin diagnóstico; disparo por sobrecorriente solo se recupera cortando VMOT [M] | MEDIO |
| STEP de U2 | GPIO32 (prohíbe GPIO14) | GPIO14 | Posible paso/salto de Y al reiniciar o subir código [M] | MEDIO-ALTO |
| AIN2 / PWMA de U3 | GPIO21 / GPIO19 | GPIO2 / GPIO15 | No: pull-downs del TB6612 (~200 kΩ [M]) compatibles con arranque | BAJO |
| STBY de U3 | GPIO18 + 10 kΩ a GND | R1 a 3V3 | No crítico: la garra arranca en STOP | BAJO |
| Pines de P3 | 1 M1, 2 GND, 3 C1, 4 C2, 5 VCC, 6 M2 | 1 AO1, 2 3V3, 3 C1, 4 C2, 5 GND, 6 AO2 | Posible: cable típico del JGA trae GND en 2 y VCC en 5 [M] → polaridad invertida del encoder | **ALTO** (verificar con el motor real) |
| Pull-ups del encoder | 10 kΩ + 1 kΩ + 1 nF | Ninguno | Solo si el encoder no los trae | MEDIO |
| VCC del encoder | 3V3 [S] | 3V3 | Confirmar que el Hall funciona a 3.3 V | MEDIO |
| Capacitor en VMOT | 100 µF + 100 nF por driver | Solo C1 470 µF | Pololu exige ≥47 µF cerca [V] | MEDIO |
| Fusible | F1 5 A | No | Sin protección ante cortocircuito | MEDIO |
| TVS / regeneración | SMBJ12A | No | Solo C1 absorbe | BAJO-MEDIO |
| Disipación de D1 | Cobre ≥2 cm² | Sin indicación | ~1–1.5 W a 2–3 A | MEDIO (layout) |
| VM de la garra | U5 a 6 V si aplica | 12 V | Si el JGA es de 6 V, limitar PWM ≤50 % | MEDIO |
| Paro, freno, VM_SENSE, sensor corriente | Sí (mayoría opcional) | No | Mejoras | BAJO |
| UART0, GPIO12, GPIO0, flash | Libres | Libres | Bien | — |
| VCC de U3 | 3V3 | 3V3 | Bien | — |
| Bobinas en P1/P2 | Pares 1-2 / 3-4 | Pares adyacentes | Bien | — |

## 2. Errores reales del esquemático actual

1. **Los DRV8825 nunca despiertan (CRÍTICO).** Pololu [V]: SLEEP con pull-down de 1 MΩ, RESET y ENBL con 100 kΩ; SLEEP y RESET deben ir a alto. Unir RESET con SLEEP es el truco del A4988 (su placa tiene pull-up en SLEEP); en el DRV8825 no sirve. El único pull-up posible es el de 10 kΩ entre FLT y SLP, y FLT está sin conectar.
2. **Sin alimentación de la lógica sin USB (CRÍTICO, montaje final).**
3. **Sin entradas para finales de carrera (ALTO).** GPIO libres: IO32, IO33, IO13, IO16–19, IO21–23, IO36/39 (pull-up externo).
4. **Orden VCC/GND de P3 posiblemente invertido respecto al cable estándar del JGA (ALTO, verificar).** Además el JGA suele traer PH2.0 de 6 pines, no TSW 2.54 mm.
5. **Paso completo fijo (MEDIO) [V].**
6. **Sin capacitor bulk junto a cada DRV8825 (MEDIO) [V].**
7. **STEP_U2 en GPIO14 (MEDIO-ALTO, por confirmar).** Mitigación: 10 kΩ de GPIO14 a GND o mover a IO32/IO33.
8. **EN y FLT sin conectar (MEDIO).**
9. **Sin fusible (MEDIO).**
10. **Encoder sin pull-ups y alimentación a 3.3 V sin confirmar (MEDIO).**

No son errores: AIN2 en GPIO2 y PWMA en GPIO15; STBY con pull-up; 3V3 para VCC de U3 y encoder; BIN1/BIN2 sueltos.

## 3. Dónde A1 exagera y el actual está bien

- GPIO2 y GPIO15: compatibles en este circuito.
- Tres barreras por driver: exagerado; basta con SLEEP en bajo al arrancar y garra en STOP.
- Paro de emergencia, freno, VM_SENSE, INA180, TVS, buck de 6 V, filtros del encoder: mejoras.
- Fuente ≥5 A: conservador; 3–5 A razonable.
- Orden de P3: A1 también lo supone; confirmar con el motor real.
- R1 a GND en STBY: más estricto, pero el pull-up no es error.
- Numeración física distinta: no mezclar al pasar cambios; revisar que J3 no quede espejado en la huella.

## 4. Veredicto preliminar: HAY PROBLEMAS ANTES DE FABRICAR

Mínimos:
1. Despertar los DRV8825: RESET+SLEEP a un GPIO libre con 10 kΩ a GND (recomendado) o a 3V3 (mínimo).
2. Buck 12→5 V al pin 19 (verificar comportamiento USB + 5 V externos; diodo si hace falta).
3. Conectores para finales de carrera de Z e Y.
4. Confirmar con el JGA real orden de P3, voltaje del encoder y pull-ups.
5. ≥47 µF (mejor 100 µF/35 V) junto a VMOT de cada DRV8825.

Recomendados: fijar M0–M2 (1/8) o jumpers; 10 kΩ de GPIO14 a GND; FLT a GPIO; EN de Z a GPIO con 10 kΩ a 3V3; fusible 3–5 A; cobre en D1.
