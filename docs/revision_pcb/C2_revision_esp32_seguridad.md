# Revisión C2 (equipo C) — ESP32 y seguridad funcional (2026-10-22)

Verificado: datasheet ESP32 v5.3 (Tabla 3-1 strapping; IO_MUX "At Reset"/"After Reset"); guía ESP32-DevKitC V4 (J2/J3, alimentación, GPIO16/17, C15); Pololu DRV8825 #2133; datasheet Toshiba TB6612FNG (VIH, pull-downs 200 kΩ); errata ESP32 GPIO-3.11; código Arduino-ESP32 3.3.x (`esp32-hal-gpio.c`).

Estado de GPIO (At Reset → After Reset), pull interna ~75 µA ≈ 44 kΩ:
| GPIO | Uso | Estado | Consecuencia |
|---|---|---|---|
| 14 | STEP_U2 | sin pull → wpu | STEP_U2 sube durante el arranque |
| 15 | PWMA | wpu → wpu | PWMA alto al arrancar |
| 2, 4 | AIN2, AIN1 | wpd → wpd | garra en bajo al arrancar |
| 13 | libre | sin pull → wpd | relevante para A1/A2 |
| 12 | NC | wpd | — |
| 0, 5 | NC | wpu | — |
| 16, 17, 18, 19, 21, 22, 23 | propuestos | sin pull | necesitan pull-up externa |
| 25, 26, 27, 32, 33, 34–39 | STEP/DIR/encoder/propuestos | sin pull | — |

Numeración del esquemático (pin = 39 − J3) comprobada pin a pin: correcta.

## 1. Afirmaciones incorrectas o sin sustento

- A1: "GPIO5 y GPIO14 emiten PWM/alto en arranque" → Espressif documenta solo pull-up débil (GPIO5 desde reset, GPIO14 "After Reset"); el PWM viene de blogs.
- A2: "pines con PWM de arranque (1, 3, 5, 14, 15)" → GPIO1 emite log UART; 3, 5, 14, 15 solo wpu.
- A1/A2: "en reset los GPIO quedan en alta impedancia" → GPIO0/2/4/5/12/13/14/15 (y 1, 3) tienen pull débil; causa del problema de GPIO14.
- A1: GPIO13 = Z_nEN con 10 kΩ a 3V3 → wpd de GPIO13 deja EN ≈2.5 V vs VIH 2.2 V; con 4.7 kΩ ≈2.9 V. Aplica a JP3 "OFF" de A2.
- A1: "escribir niveles seguros antes de `pinMode(OUTPUT)`" → en Arduino-ESP32 3.x `digitalWrite()` en un pin no registrado no hace nada. Secuencia: `pinMode(p, INPUT)` → `digitalWrite(p, HIGH)` → `pinMode(p, OUTPUT)`, o `gpio_set_level()` antes de `gpio_set_direction()`.
- A2: "Pololu: pull-up externa en SLP ≤4.7k" → Pololu solo dice que se pueden conectar directo a 2.2–5.25 V. (Nota del coordinador: C1 sí encontró el límite de 4.7 kΩ en la página de Pololu y calcula que con FAULT activo hace falta ≤2.2 kΩ.)
- A2: margen del AMS1117 "suficiente" → justo con picos de Wi-Fi; buck a 5.2–5.3 V o medir 3V3 en picos.
- B1: OCP solo se recupera cortando VMOT → también con pulso en nRESET.
- B1: RESET+SLEEP a GPIO con 10 kΩ a GND → cada reset desenergiza Y y el brazo cae.
- B1/B2: IO36/IO39 "libres" para finales → errata GPIO-3.11 (pulsos a bajo ~80 ns con ADC/Wi-Fi/BLE); solo por sondeo con antirrebote.
- B2: pull-up de GPIO14 "posible" → documentada ("After Reset: wpu"); gravedad sube tras aplicar el CRÍTICO 1.
- B2: "Z energizado y quieto cumple" → el DRV8825 arranca su indexador en *home* (45° eléctricos); el rotor salta hasta ±2 pasos completos (≤3.6°).
- V §2: GPIO14 con 10 kΩ → 0.57 V vs VIL máx 0.7 V; "~75 µA" solo típico. Mejor 4.7 kΩ (~0.32 V) o mover STEP_U2 a IO32.
- V §3c: "costo: tras sobrecorriente hay que apagar 12 V" → mientras el fallo esté enclavado U2 queda deshabilitado: Y pierde par y puede caer; con RST fijo no se rearma por firmware.
- V §3f: pull-down de STBY → Toshiba confirma 200 kΩ internos en STBY/AIN/BIN/PWM; con R1 10 kΩ STBY ≥3.0 V. Solo confirmar que SparkFun no añade otra.

Correcto: numeración y §3a del veredicto; GPIO16/17 solo WROOM/SOLO-1; "una sola fuente" de Espressif; RST/SLP del DRV8825; GPIO34/35 solo entrada y no toleran 5 V; GPIO2 en bajo para descarga; GPIO2/4/15 con el TB6612.

## 2. Problemas que nadie detectó

1. **Salto al energizar vs "sin movimiento al encender":** con RST/SLP a 3V3 y EN suelto, Z e Y saltan hasta ±2 pasos al aparecer VMOT. En Z se evita con EN_Z en alto por hardware. En Y: pequeño salto vs brazo que cae → decisión documentada que aprueba la usuaria.
2. **El 3V3 de la DevKitC pasa a ser el "freno" de Y:** si cae el 3V3 (jumper del buck abierto, quitar USB, P3 invertido en corto sobre 3V3, falla del AMS1117), SLP baja y Y queda libre.
3. **GPIO14 se combina con el CRÍTICO 1:** hoy los drivers duermen; tras corregir RST/SLP, U2 está despierto en todo reset/carga y la wpu (~2.28 V, cerca de VIH) puede dar pasos de Y en cada reinicio.
4. **C15 de la DevKitC V4:** en placas antiguas puede arrancar en modo descarga; sin USB = robot muerto. Probar ~10 arranques en frío solo con 12 V.
5. **Arduino-ESP32 3.3.x:** sin la secuencia INPUT → digitalWrite → OUTPUT, `pinMode(OUTPUT)` saca un 0 breve (EN_Z en IO33 habilitaría Z un instante; RST/SLP en IO18 dormiría y reiniciaría el indexador).
6. **Garra sin protección de hardware ante cuelgue:** STBY fijo y TB6612 sin límite de corriente. Watchdog: un reset deja GPIO4/GPIO2 en wpd → STOP.
7. **Sin verificar:** si el ROM en modo descarga (SDIO slave en GPIO2/4/12/13/14/15) cambia las pulls. Probar con 12 V apagado y motor de la garra desconectado, sonda lógica en AIN1/AIN2/PWMA/STEP_U2 durante una carga.
8. **Periféricos por defecto:** IO21/22 = I2C (`Wire`), IO18/19/23 = VSPI. Sin conflicto si no se llama `Wire.begin()`/`SPI.begin()`; anotarlo en `ConfigRobot.h`.

## 3. Cambios del veredicto que introducen problemas

- **RST/SLP fijos a 3.3 V:** correcto para Y, pero obliga a (a) pull-down de STEP_U2 imprescindible, 4.7 kΩ, o mover a IO32; (b) EN_Z con pull-up para que Z no salte; (c) documentar que una sobrecorriente suelta Y y solo se recupera apagando 12 V. La opción IO18 con pull-up a 3V3 es válida con secuencia anti-glitch.
- **Pines IO16/17/19/21/22/23/33/18:** sin strapping ni señales de arranque ni pulls; con pull-ups externas bien. IO16/17 solo WROOM-32/SOLO-1. FLT válido con SLP alto. IO33 e IO18 requieren secuencia anti-glitch.
- **Jumper del buck:** abierto y sin USB → ESP32 apagada, SLP baja, Y cae, el robot no arranca. Quitarlo o dejarlo cerrado por defecto y rotulado; con SS34 y buck ≤5.0 V la USB no recibe corriente de vuelta mientras VBUS ≥ ~4.6 V.
- **GPIO2/GPIO15 con el TB6612:** sin problema (PWMA alto, AIN1/AIN2 bajos = STOP; descarga intacta). Nunca añadir pull-up ni LED a 3V3 en GPIO2; en firmware fijar AIN en bajo antes de `ledcAttach`.

## 4. ¿De acuerdo con "HAY PROBLEMAS ANTES DE FABRICAR"?

**Sí** (drivers dormidos, sin alimentación sin USB, sin entradas de homing; cualquiera basta). Pero el veredicto está incompleto en seguridad: GPIO14 se vuelve activo con el cambio 1, salto al energizar, dependencia de Y respecto del 3V3, jumper que puede soltar el brazo.

## 5. IMPRESCINDIBLES corregidos (ESP32 y seguridad)

1. RST+SLP de U1 y U2 a 3V3 directo (o IO18 con pull-up a 3V3).
2. STEP_U2: 4.7 kΩ a GND o mover a IO32 (pin 7). Opcional 4.7–10 kΩ en STEP_U1.
3. EN_U1 (Z) a IO33 (pin 8) con 4.7–10 kΩ a 3V3 (Z deshabilitado hasta armar); recomendado si la usuaria acepta ±2 pasos en Z. EN_U2 suelto como decisión documentada (opcional huella a GPIO con pull-down).
4. Buck 12→5 V ≥1 A → SS34 → pin 19 con 10 µF + 100 nF; sin jumper o cerrado por defecto y rotulado; verificar ≥4.5 V y 3V3 estable con Wi-Fi; 10 arranques en frío sin USB.
5. Finales P4/P5 en IO22/IO21/IO23/IO19 (no IO36/39) con 10 kΩ (o 4.7 kΩ) a 3V3, 1 kΩ serie, 100 nF, NC a GND, sondeo con antirrebote.
6. Orden y polaridad de P3 contra el encoder real (un error también tumba el 3V3 y suelta Y).
7. Huella de U0 = símbolo (pad 1 = 3V3 arriba izquierda, pad 20 = CLK abajo derecha, pad 38 = GND arriba derecha; 1:1; distancia entre filas; WROOM-32).
8. 100 µF/35 V + 100 nF junto a VMOT de U1 y U2.

Recomendados con más peso: FLT U1 → IO16, FLT U2 → IO17 (única forma de saber que Y perdió par); fusible 3–5 A.

Notas de firmware: secuencia anti-glitch en EN, RST/SLP, STEP; AIN en bajo antes del PWM; watchdog; nunca armar automáticamente; `while(!Serial)` innecesario.
