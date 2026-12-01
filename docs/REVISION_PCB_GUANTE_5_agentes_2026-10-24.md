# Revisión de la PCB del guante: 5 agentes (2026-10-24)

Enfoques: pines de la ESP32, alimentación, periféricos, layout y fabricación, abogado del diablo. Solo la electrónica y la placa (el firmware queda fuera).

| Agente | Veredicto |
|---|---|
| Pines de la ESP32 | Va a funcionar |
| Alimentación (LiPo → TP4056 → MT3608 5 V → J4 → SW1 → VIN) | Funciona con reservas (ninguna obligatoria en la placa) |
| Layout y fabricación | Funciona con reservas |
| Periféricos | **No va a funcionar como se ve** (SW1 y botones) |
| Abogado del diablo | **No va a funcionar como se ve** (SW1 y botones) |

## 🔴 Obligatorio (2 agentes lo encontraron por separado; Claude lo comprobó en las capturas)

1. **SW1:** el pad cuadrado (pin 1, sin conectar) está en el **centro** de la huella, y J4+ y VIN van a los dos extremos. En un interruptor deslizante SPDT el común es la pata central, así que la batería nunca llega a VIN.
   - **Corrección:** VIN al pad central (o una huella con el pin 2 al centro). Antes, confirmar con el multímetro cuál es el común del interruptor físico.
2. **Huella de los botones SW2–SW5:** a escala mide ~12.5 × 5 mm, que es `SW_PUSH_12mm`. Un botón de 6×6 mm no entra.
   - **Corrección:** `Button_Switch_THT:SW_PUSH_6mm`, o comprar botones de 12×12.
   - Posible causa del botón "siempre presionado" del prototipo (no confirmado).
3. **Huella de C2 (100 nF):** es de electrolítico SMD y un cerámico 0805 no alcanza a cubrir los pads. Cambiar a `Capacitor_SMD:C_0805_2012Metric_Pad1.18x1.45mm_HandSolder`.

### Seguimiento (2026-10-24, con la captura `Downloads\g.jpeg`)
- **Botones:** la usuaria confirma que tiene los botones que corresponden a la huella → cerrado.
- **C2:** ya tiene la huella 0805 (las capturas que vieron los agentes eran anteriores) → cerrado.
- **SW1, confirmado con la captura:**
  - Orden de pads en la huella: **3 – 1 – 2**, con el **pad 1 al centro**, sin conectar.
  - El pad 3 va a J4 pin 1 (batería +) y el pad 2 a J5 pin 15 (VIN).
  - En el interruptor físico, la pata central es la común, así que VIN y la batería quedan en los dos extremos y nunca se unen.
  - Corrección propuesta: en el esquemático, **VIN → SW1 pin 1 (centro)**, J4 pin 1 → SW1 pin 3, y SW1 pin 2 sin conectar.
  - Antes de corregir, confirmar con el multímetro en el interruptor real.

## 🟡 Recomendado
- Serigrafía: "VCC" en el pin 8 de J2 (el GY-521 puede entrar al revés), nombres de pines en J1 y "+ / −" en J4.
- 8–12 vías GND entre capas, sobre todo en los dedos.
- Esquinas internas de los dedos redondeadas (radio ≥ 1.5 mm) para que no se rompan; alejar del borde la pista de SW2.
- VIN y 3.3V de 0.5 mm o más.
- SW1 de 1 A o más si la huella lo permite (los SS12D00 son de 0.5 A, justo los picos).
- Reglas de JLC en KiCad: pista y separación ≥ 0.15–0.2 mm, cobre al borde 0.3 mm. Correr el DRC con las zonas rellenas.

## ⚪ Fuera de la placa
- MT3608 a 5.0 V antes de conectarlo. Revisar la polaridad del cable de J4.
- SW1 apagado no desconecta el TP4056 ni el MT3608 de la LiPo; desconectar la batería si se va a guardar.
- USB y batería a la vez: la DevKit suele traer un diodo en VBUS (comprobar con el multímetro en modo diodo). Regla: SW1 apagado al programar.
- Pantalla: confirmar que es una ST7789 de 7 pines sin CS (y no un OLED con CS en el pin 7).
- Firmware: ver `docs/NOTAS_FIRMWARE_GUANTE.md`.

- **SW1 CORREGIDO** (`Downloads\a.jpeg`): centro (pad 1) → VIN, pad 3 → J4+, pad 2 sin conectar. Pistas de 0.4 mm en todo el guante: correcto. Las 3 correcciones obligatorias quedan cerradas.
