# Verificación del esquemático final — 3 agentes (2026-10-23)

Documento verificado: `esquematico/CONEXIONES_VERSION_FINAL_2026-10-23.md` (la usuaria confirma que coincide con su Altium).

| Verificador | Enfoque | Veredicto |
|---|---|---|
| 1 | Pinouts reales (Espressif DevKitC V4, Pololu DRV8825 #2133, esquemático SparkFun TB6612 v11) | ✅ **Conexiones correctas respecto a pinouts** |
| 2 | ¿Funciona cada función? | ✅ **El esquemático va a funcionar** — sin correcciones obligatorias |
| 3 | Abogado del diablo | ✅ **No encontré errores que impidan funcionar** |

**No hay correcciones obligatorias al esquemático.**

## Lo verificado

- Numeración de U0 (1, 5, 6, 7, 8, 9, 10, 11, 12, 14, 23, 24, 26, 32, 38), DRV8825 (1–16) y ROB-14450 (1–16) coincide con los módulos reales.
- Redes completas y coherentes; ningún pin en dos redes; ninguna red de un solo nodo.
- Motor Z: STEP IO26, DIR IO25, EN IO33 con R2 → arranca deshabilitado (~3.0 V en EN). RST/SLP a 3.3V despiertan el driver. M2 a 3.3V → 1/16.
- Motor Y: STEP IO32 (sin pull ni actividad en arranque → sin pasos al reiniciar), DIR IO27, EN suelto → siempre habilitado, sostiene el brazo mientras haya 12 V y USB.
- Garra: en reset AIN1 = L, AIN2 = L, PWMA = H → STOP. STBY ≈ 3.14 V (R1 vs 200 kΩ interna). Carga por USB funciona con IO2 e IO15 conectados.
- Encoder: IO34/IO35 con R3/R4 a 3.3V; PCNT.
- Alimentación: D1 bien orientado; C1, C2, C4 con (+) en 12V VM; desacoplo cumple Pololu; riel 3.3V con < 20 mA extra.
- Arranque/carga: IO0, IO2, IO5, IO12, IO15 en estados correctos; ningún movimiento no deseado.

## Condiciones (no son cambios de placa)

1. **⚠️ Crítico — cable del encoder en J2:** armar la carcasa 1×6 **por función**, con multímetro y la serigrafía del encoder real: **VCC → J2 pin 5, GND → J2 pin 2**. El orden típico impreso en el encoder (M1 GND C1 C2 VCC M2) no coincide con J2 ni invertido; no copiar el orden del conector blanco. VCC/GND cruzados dañan el encoder. M1/M2 o A/B cruzados solo invierten el sentido (se corrige en firmware). Si se prefiere, intercambiar en la placa solo las redes de J2 pin 2 y pin 5.
2. **J2 insertado girado o desplazado un pin** puede dañar el encoder o la ESP32: carcasa 1×6 marcada, triángulo de pin 1 en la serigrafía, medir 3.3 V entre VCC y GND del encoder con solo USB antes de mover el JGA.
3. **Encoder a 3.3 V:** confirmarlo en protoboard (algunos Hall piden ≥ 4.5 V).
4. **Corriente de la garra trabada:** el TB6612 da 1.2 A continuos sin límite propio → PWM limitado (≤ 50–60 %), tiempo máximo de cierre, detección de bloqueo con encoder. Medir la corriente de bloqueo con la fuente limitada. Solo si no alcanza: canales A y B en paralelo (opcional).
5. **Vref:** 0.5–0.6 V (≈ 1.0–1.2 A) si la resistencia sensora dice R100; probar que Y sostenga el brazo.
6. **ROB-14450:** confirmar en la placa física que VM queda frente a PWMA y los GND de los extremos frente a frente; continuidad entre pines 3, 8, 9 del símbolo.
7. **P1/P2:** pines 1-2 y 3-4 deben ser cada uno una bobina (~1.5–2 Ω).
8. **Escenarios:** sin 12 V o sin USB, Y suelta el brazo (sin daño). Encender USB → 12 V; apagar 12 V → USB. Tras cada reset o cada vez que se energizan los 12 V, volver a fijar el cero.
9. D1 sin camino de regreso para energía de frenado: usar rampas de desaceleración (riesgo bajo).

## Pines y constantes para el firmware

```cpp
// Motor Z (U1)
const int PIN_Z_STEP = 26;
const int PIN_Z_DIR  = 25;
const int PIN_Z_EN   = 33;   // activo en LOW; HIGH = deshabilitado. Init: INPUT -> HIGH -> OUTPUT

// Motor Y (U2) — sin pin EN (siempre habilitado)
const int PIN_Y_STEP = 32;   // ya NO es 14
const int PIN_Y_DIR  = 27;

// Ambos steppers
const int MICROSTEP = 16;
const int PASOS_POR_VUELTA_MOTOR = 3200;
// Pulsos STEP >= 1.9 us; DIR estable >= 650 ns antes del flanco; AccelStepper: setMinPulseWidth(3)

// Garra (U3) — STBY fijo en alto
const int PIN_G_AIN1 = 4;
const int PIN_G_AIN2 = 2;
const int PIN_G_PWM  = 15;   // AIN1/AIN2 en LOW antes de ledcAttach(15, 20000, 10)

// Encoder (sin pull internas en estos pines; R3/R4 externas)
const int PIN_ENC_A = 34;
const int PIN_ENC_B = 35;    // PCNT con driver/pulse_cnt.h + filtro de glitches
```

General: watchdog activo; nunca armar automáticamente; posición desconocida tras reset → exigir comando de cero; ESP-NOW con timeout (~500 ms) que detiene motores.
