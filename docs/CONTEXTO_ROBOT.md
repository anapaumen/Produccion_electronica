# Contexto: Hardware del robot (PCB de 3 actuadores)

> Documento de arranque rápido para retomar el proyecto en otra sesión/computadora. Si hay duda de detalle, la fuente de verdad sigue siendo `esquematico/CONEXIONES_VERSION_FINAL_2026-10-24.md` y `ESTADO_ACTUAL.md`.

## Qué es

Placa única con una ESP32-DevKitC (U0) que controla 3 actuadores:

| Actuador | Movimiento | Motor | Driver | Pines (ESP32) |
| --- | --- | --- | --- | --- |
| Motor Z | Gira la base | Paso a paso 17HS4401 (~1.5 Ω/fase) | DRV8825 (U1) — conector P1 | STEP 26, DIR 25, EN 33 (activo bajo, R2 10kΩ a 3.3V) |
| Motor Y | Inclina el brazo | Paso a paso 17HS4401 | DRV8825 (U2) — conector P2 | STEP 32, DIR 27 (EN sin conectar → siempre habilitado) |
| Garra | Abre/cierra (subactuada) | Motorreductor JGA25-370 con encoder | ROB-14450/TB6612 (U3) — conector J2 | AIN1 **15**, AIN2 2, PWM **4**; encoder A=34, B=35 (R3/R4 10kΩ a 3.3V) |

Sin finales de carrera ni rotación en X; el cero de cada eje se fija por comando tras llevarlo a una marca física. ESP32 alimentada por USB desde la laptop (sin regulador). 1/16 de micropaso en ambos steppers → 3200 pasos/vuelta.

## Decisiones de diseño vigentes (Altium)

- Drivers DRV8825 (Z, Y) con RST+SLP → 3.3V (el DRV8825 tiene pull-down interno en SLEEP/RESET, al revés que el A4988 — no asumir pull-up).
- P1/P2: pin 3 = A1, pin 4 = A2 (invertido respecto al diseño original para evitar un cruce de pistas en el layout). Efecto: el motor gira al revés; se corrige invirtiendo DIR en firmware o volteando el conector a mano.
- Garra: AIN1=IO15 y PWMA=IO4 (intercambiados el 2026-10-24 respecto a la primera verificación, por ruteo). Arranca en freno/STOP.
- Micropasos: M2 a 3.3V, M0/M1 sin conectar → 1/16.
- Sin fusible, sin finales de carrera: fuente de 12V con límite de corriente actúa como protección; cero se fija por comando.
- Antena: sin recorte de cobre (decisión de la usuaria) — **pendiente de verificar el RSSI al armar**, porque normalmente sí se recomienda el recorte.
- Sin agujeros de montaje M3. Serigrafía solo en J1 y J2 (P1/P2 sin etiqueta).
- Orden de encendido: USB → 12V. Apagar: 12V primero, luego USB.
- J2 (antes "P3"), header hembra 1×6 para el JGA+encoder: 1=M2, 2=GND, 3=B(IO35), 4=A(IO34), 5=3.3V, 6=M1. **Crítico:** armar el cable por función con multímetro (VCC→pin 5, GND→pin 2), no copiar el orden impreso en el encoder — cruzar VCC/GND lo daña.
- Desacoplo: U1 con C2(100µF)+C4(100nF); U2 con C3(100µF)+C5(100nF); C1 470µF a la entrada (junto a D1/J1).
- Anchos de pista: 12V/GND 2mm (clase Potencia), motores 1mm (clase Motor), 3.3V 0.5mm, señales 0.3mm.

## ⚠️ Inconsistencia encontrada (no corregida, pendiente de que la usuaria confirme)

`docs/revision_pcb/VERIFICACION_ESQUEMATICO_FINAL_3_agentes.md` (2026-10-23) trae un bloque de constantes de firmware con:
```cpp
const int PIN_G_AIN1 = 4;
const int PIN_G_PWM  = 15;
```
Esto es **anterior** al intercambio de IO15/IO4 confirmado el 2026-10-24 (ver `CONEXIONES_VERSION_FINAL_2026-10-24.md` y `ESTADO_ACTUAL.md`, que coinciden en **AIN1=15, PWM=4**). Si alguien copia ese snippet de 10-23 tal cual, programaría los pines de la garra al revés. Usar siempre los valores de `ESTADO_ACTUAL.md` / `CONEXIONES_VERSION_FINAL_2026-10-24.md` como vigentes; el bloque de código de ese md de verificación quedó desactualizado y conviene no borrarlo (es historial) pero no usarlo como referencia de pines.

## Quién suelda cada pieza (pedido JLC 2026-10-25, PCBA Economic, 2 placas)

- **JLC coloca:** D1 (C552915), R1–R4 (C17414), C4/C5 (C28233, 100nF 0805).
- **A mano (la usuaria):** C1 (470µF Ø10×13.5, ya lo tienen), C2/C3 (100µF Ø8, ya los tienen), J1 (bornera 2 pines ×2, ya la encontraron), J2, P1, P2, U0 (ESP32), U1/U2 (DRV8825 ×2), U3 (TB6612/ROB-14450).

## Estado actual (2026-12-01)

- Placa del robot **recibida y completamente armada** (2026-11-20).
- Pendiente de compra: ninguno para el robot (todo confirmado comprado/en almacén).
- **✅ Motor Z (P1/U1) conectado y probado con éxito (2026-12-01):**
  - Fuente de banco (GW Instek GPE-3323) en modo Independent, CH1 a 12.0V con límite de corriente 1.0A, conectada a J1 (pin1=12V+, pin2=GND) — en un intento inicial se invirtió la polaridad por error y **D1 bloqueó el paso de corriente (0A), confirmando en la práctica que la protección contra polaridad invertida funciona**; sin daño, se corrigió y se continuó.
  - Pares de bobinas del motor identificados por continuidad con multímetro (~1.5Ω por par) y conectados a P1 (conector con carcasa de pines hembra, ya agrupados por pares de fábrica — no importa qué par va en pines 1-2 vs 3-4, es simétrico).
  - VREF de U1 medido y ajustado con el trimpot del módulo DRV8825: de ~1.657V (fábrica) a **~0.257V** (límite de corriente ≈0.5A, valor bajo de arranque a propósito).
  - Sketch de prueba `firmware/prueba_motor_z_p1/prueba_motor_z_p1.ino` (STEP=26, DIR=25, EN=33): habilita el driver, da 400 pasos lentos al mandar `g` por Monitor Serie, y lo deshabilita otra vez. **Probado: el motor giró, consumo bajo (0.01–0.02A), sin calentamiento.**
- **✅ Motor Y (P2/U2) conectado y probado con éxito (2026-12-01):**
  - Mismo proceso que motor Z: pares de bobinas identificados por continuidad, VREF de U2 ajustado de fábrica a **~0.24V** (límite ≈0.48A), conectado a P2. Driver U2 siempre habilitado al energizar (EN no conectado a la ESP32 por diseño) — se sintió la corriente de retención (eje "duro") al encender, con 0.08A de consumo, sin calentamiento.
  - Sketch de prueba: `firmware/prueba_motor_y_p2/prueba_motor_y_p2.ino` (STEP=32, DIR=27, sin control de EN). **Resultado: giró bien, lento y parejo.**
  - ⚠️ **Nota de fiabilidad (no bloqueante):** en las primeras pruebas, con ambos motores 17HS4401 probados primero en P1 (ahí los dos funcionaron bien), al pasar a P2 el motor no giraba las primeras veces (el Monitor Serie mostraba "Girando..." pero sin movimiento), y luego funcionó. Se sospechó que el EN de U2 — que queda flotando, sin pull-up/down ni control de la ESP32 — pudiera leer un estado indefinido. Se probaron 4 ciclos completos de apagado/encendido después y **giró las 4 veces sin falla**, lo que apunta más a un conector de P2 mal asentado en ese momento (por el ir y venir de probar los dos motores) que al EN flotando. **Si vuelve a fallar de forma intermitente en el futuro, la solución pendiente es poner un jumper del pin EN de U2 a GND** para fijarlo habilitado de forma permanente, en vez de dejarlo flotando.
- **Pendientes físicos ("al armar"), aún sin hacer:**
  - Probar el encoder del JGA a 3.3V (algunos encoders Hall piden ≥4.5V — confirmar en protoboard).
  - Revisar el RSSI con `pruebareceptora.ino` (≈ −60/−70 dBm, 0% pérdida) — la placa no tiene recorte de cobre bajo la antena.
  - Medir corriente de la garra trabada (12V, fuente limitada, <1s) — dato aún sin confirmar.
  - Confirmar si el brazo (eje Y) cae al desenergizarse y si hace falta una solución mecánica.
- **Firmware pendiente para el robot** (después de las pruebas físicas): pines de garra `G_AIN1 15`, `G_PWM 4` en el sketch; posible inversión de DIR por el cambio de P1/P2; sketch de prueba del motorreductor (abrir/cerrar/detener, PWM ≤60%, tiempo máximo); jog manual más completo (ambos sentidos, velocidad variable) + "fijar cero" + límites por software para los steppers.

## Proyecto Altium en el repo (`altium_robot/`, cargado 2026-12-01)

- Proyecto completo: `Motores.PrjPcb` (proyecto), `Sheet1.SchDoc` (esquemático), `PCB1.PcbDoc` (layout), `Motores.BomDoc`, y `Project Outputs for Motores/` (Gerbers, taladros, pick & place, BOM en `.xlsx`, reporte DRC). **No se incluyó** `History/` (versionado local de Altium, ~120 MB, se regenera solo) ni `__Previews/` (caché); ver `.gitignore`.
- `SchDoc` y `PcbDoc` son formato binario propio de Altium (OLE compound file): **no se pueden leer ni abrir como texto**, solo con Altium Designer instalado. Lo que sí se pudo leer y verificar como texto plano: el BOM, el pick & place (posición y rotación de cada componente) y el reporte DRC.
- **DRC (`Design Rule Check - PCB1.drc`, 2026-10-24): 0 violaciones** en las 18 reglas corridas (clearance, cortos, ancho de pista por clase de red, anillo mínimo, hole-to-hole, antenas, etc.).
- **Clases de red confirmadas en el DRC, coinciden con lo documentado arriba:** `Potencia` (gap 0.3mm, ancho 1.5–3mm, preferido 2mm), `Motor` (ancho 0.8–2mm, preferido 1mm), `3.3V` (ancho 0.4–1mm, preferido 0.5mm), señales generales (ancho 0.15–0.3mm, preferido 0.2mm).
- **Componentes del pick & place, confirman el pinout/posición documentados arriba:** U0 ESP32-DevKitC, U1/U2 DRV8825 (stepper driver), U3 ROB-14450 (TB6612FNG), D1 Schottky SS54FSH, J1 bornera 2 pines, J2 header 6 pines (JGA+encoder), P1/P2 headers 4 pines, R1–R4 10kΩ 0805, C1 470µF, C2/C3 100µF, C4/C5 100nF. Todo consistente, sin sorpresas.

## Archivos relacionados

- `esquematico/CONEXIONES_VERSION_FINAL_2026-10-24.md` — fuente de verdad de todas las conexiones (reemplaza a la del 10-23).
- `docs/revision_pcb/VERIFICACION_ESQUEMATICO_FINAL_3_agentes.md` — verificación de pinouts y condiciones críticas de armado (ver advertencia arriba sobre el snippet desactualizado).
- `docs/REGLAS_DISENO_JLC_ALTIUM.md` — reglas de diseño JLC→Altium usadas en el layout.
- `docs/CHECKLIST_LAYOUT_PCB.md`, `docs/DIAGRAMA_ACOMODO_PCB.jpg` — checklist y diagrama de acomodo del layout (ya completado).
- `altium_robot/` — proyecto Altium real (esquemático, PCB, Gerbers, BOM, DRC). Ver nota arriba.
- `ESTADO_ACTUAL.md` — estado general del proyecto, compras e historial completo.
