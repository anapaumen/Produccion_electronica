# Recomendaciones prácticas para la placa del robot

**Fecha:** 2026-10-22. Basadas en el esquemático v3 (`esquematico/descripci_n_del_esquem_tico_electr_nico.md`).
Guardadas para retomarlas cuando empiecen las pruebas con motores.

> ⚠️ **Actualización 2026-10-22:** la revisión por agentes (`revision_pcb/INFORME_FINAL_revision_pcb.md`) encontró que con el esquemático actual los DRV8825 quedan **dormidos** (RST+SLP sin voltaje), así que los motores paso a paso **no** estarían "siempre energizados" como dice abajo. Estas recomendaciones aplican una vez corregida la placa.
>
> **Actualización 2026-10-23:** con las conexiones acordadas (ver `ESTADO_ACTUAL.md`): EN del motor Z ya va a IO33 (punto 5 resuelto para Z); R3 de 4.7 kΩ en STEP_U2 reduce el riesgo del punto 4, pero conviene mantener el orden de encendido (USB primero, 12 V después; apagar 12 V primero); no habrá fusible ni regulador (la ESP32 va por USB, punto 10). Cada punto: qué hacer ya con la placa armada, y qué cambiar si se hace otra versión de la PCB (opcional).

## Antes de conectar los 12 V

1. **Ajustar Vref de los DRV8825 sin motores conectados.**
   Desconectar motores de P1/P2 → USB a la ESP32 → 12 V → multímetro en DC (negra en GND, roja en el tornillo del potenciómetro) → girar hasta **0.6 V** (≈1.2 A). Repetir en el otro driver. Apagar 12 V y conectar motores.
2. **Orientación del cable del JGA.** VCC del encoder → P3 pin 2; GND → P3 pin 5. Marcar conector y placa con plumón.
   Otra PCB: conector con guía (tipo JST).
3. **Voltaje del JGA.** Si es menor a 12 V, limitar PWM en código (la placa le entrega ≈11.5 V).

## Durante las pruebas

4. **Orden de encendido** (por IO14 en STEP_U2): encender USB → esperar 2 s → 12 V. Apagar o subir código: quitar 12 V primero.
   Otra PCB: mover STEP_U2 a IO13, IO32 o IO33.
5. **Motores paso a paso siempre energizados:** disipador en cada DRV8825; desconectar 12 V cuando no se prueba; en código "detener" = no mandar pasos.
   Otra PCB: EN de ambos DRV8825 a un GPIO libre (p. ej. IO13) con 10 kΩ a 3.3 V.
6. **Paso completo (vibración):** rampas de aceleración en código, 200 pasos/vuelta.
   Otra PCB: M1 a 3.3 V → 1/8 de paso.
7. **TB6612 siempre habilitado:** detener con AI1 = AI2 = LOW + tiempo máximo de movimiento.
   Otra PCB: STBY a GPIO libre con 10 kΩ a GND.
8. **Encoder sin pulsos:** si la plaquita no trae pull-ups, soldar 10 kΩ de cada señal a 3.3 V.
9. **Encoder cuenta al revés:** invertir canales en código (no tocar la placa).
10. **ESP32 solo por USB:** mantener el USB conectado (laptop o cargador).
    Otra PCB: regulador 12 V → 5 V (p. ej. MP1584) hacia EXT_5V.

## Lista antes de la primera prueba

- [ ] Vref = 0.6 V en ambos DRV8825, sin motores.
- [ ] Disipadores puestos.
- [ ] Cable del JGA revisado y marcado.
- [ ] Voltaje del JGA y corriente de la fuente anotados.
- [ ] Orden de encendido: USB primero, 12 V después; apagar 12 V primero.
