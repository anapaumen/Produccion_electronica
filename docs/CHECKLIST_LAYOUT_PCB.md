# Checklist de layout — PCB del robot (2026-10-23)

Basado en `esquematico/CONEXIONES_VERSION_FINAL_2026-10-23.md`. Placa de 2 capas, cobre 1 oz (estándar JLC).
Orden general: **colocar → potencia → tierra → 3.3V → señales → serigrafía → revisión.**

## Anchos de pista

| Tipo | Redes | Ancho |
|---|---|---|
| Entrada 12 V | `12V` (J1 → D1), `12V VM` (D1 → C1 → bifurcación) | 2.0 mm o polígono |
| Ramas 12 V a drivers | `12V VM` → U1 p16, U2 p16, U3 p1 | 1.5 mm |
| GND de potencia | J1 p2, C1 (−), U1/U2 p15, U3 p3/8/9 | Plano inferior (o 2.0 mm) |
| Bobinas steppers | U1/U2 p11–14 → P1/P2 | 1.0 mm |
| Motor garra | U3 p4/p5 → J2 p6/p1 | 1.0 mm |
| 3.3V | U0 p1 → U3 VCC, J2 p5, RST/SLP/M2, R1–R4 | 0.5 mm |
| Señales | STEP, DIR, EN_U1, AI_1/2, PWM JGA, Pin3/4 JGA, STBY U3 | 0.3 mm |

Separación: 12 V/motores vs. resto ≥ 0.3 mm; señales ≥ 0.2 mm. Vías de potencia: 2–3 en paralelo (0.4/0.8 mm); señales 0.3/0.6 mm. En Altium: Net Classes `POTENCIA`, `MOTOR`, `SEÑAL` con regla de ancho.

## Checklist

### Fase 1 — Preparación
- [ ] 1. Reglas JLC: pista ≥ 0.127, separación ≥ 0.127, taladro ≥ 0.3, cobre a borde ≥ 0.3 mm.
- [ ] 2. Net Classes y anchos.
- [ ] 3. Contorno de placa.

### Fase 2 — Colocar componentes
- [ ] 4. J1, P1, P2, J2 en los bordes, apuntando hacia afuera.
- [ ] 5. ESP32 con USB al borde, antena hacia adentro.
- [ ] 6. Keepout de cobre (Top y Bottom) bajo la antena.
- [ ] 7. U1 junto a P1, U2 junto a P2, U3 junto a J2.
- [ ] 8. D1 y C1 pegados a J1.
- [ ] 9. C2+C3 pegados a U1 (p16/p15), C4+C5 pegados a U2, < 5 mm; el de 100 nF más cerca.
- [ ] 10. R3/R4 cerca de J2; R1 cerca de U3; R2 cerca de U1.
- [ ] 11. Potencia de un lado, ESP32/señales del otro; 12 V lejos de la antena.
- [ ] 12. Prueba de papel 1:1 con módulos reales antes de rutear.

### Fase 3 — Potencia
- [ ] 13. `12V`: J1 p1 → D1 ánodo, 2.0 mm.
- [ ] 14. `12V VM`: D1 cátodo → C1 (+), 2.0 mm.
- [ ] 15. `12V VM` desde C1 en árbol a U1 p16, U2 p16, U3 p1, 1.5 mm.
- [ ] 16. C2/C3 a U1 p16/p15 y C4/C5 a U2 p16/p15, cortas y ≥ 1.0 mm.
- [ ] 17. Cobre amplio en ánodo y cátodo de D1.

### Fase 4 — Salidas a motores
- [ ] 18. U1 p11–14 → P1, 1.0 mm.
- [ ] 19. U2 p11–14 → P2, 1.0 mm.
- [ ] 20. U3 p4 → J2 p6, U3 p5 → J2 p1, 1.0 mm.

### Fase 5 — Tierra
- [ ] 21. Plano GND inferior, excepto zona de antena.
- [ ] 22. Todos los GND al plano; potencia con ≥ 2 vías.
- [ ] 23. Plano sin islas.

### Fase 6 — 3.3V (0.5 mm)
- [ ] 24. U0 p1 → U3 p2, J2 p5, R1, R2, R3, R4, U1 p4/5/6, U2 p4/5/6.
- [ ] 25. RST+SLP (p5+p6) unidos y a 3.3V; M2 (p4) a 3.3V, en ambos drivers.

### Fase 7 — Señales (0.3 mm)
- [ ] 26. Z: U0 p10 → U1 p7 (STEP), U0 p9 → U1 p8 (DIR), U0 p8 → U1 p1 (EN) + R2.
- [ ] 27. Y: U0 p7 → U2 p7 (STEP), U0 p11 → U2 p8 (DIR).
- [ ] 28. Garra: U0 p26 → U3 p14, U0 p24 → U3 p15, U0 p23 → U3 p16; R1 → U3 p13.
- [ ] 29. Encoder: J2 p4 → R3 → U0 p5; J2 p3 → R4 → U0 p6; lejos de pistas de motor.
- [ ] 30. U0 p12 (IO14) sin conectar.

### Fase 8 — Serigrafía
- [ ] 31. Contorno y pin 1 de U0–U3; "VMOT" en DRV8825; "USB".
- [ ] 32. J1: "+12V / GND", "12 V MÁX".
- [ ] 33. "P1 = Z BASE", "P2 = Y BRAZO".
- [ ] 34. J2: `M2 GND B A 3V3 M1` + triángulo pin 1.
- [ ] 35. "+" en C1, C2, C4; cátodo en D1.

### Fase 9 — Revisión
- [ ] 36. DRC sin errores.
- [ ] 37. Comparar contra `CONEXIONES_VERSION_FINAL_2026-10-23.md`.
- [ ] 38. Antena sin cobre, pistas ni vías.
- [ ] 39. Polaridad de C1, C2, C4, D1.
- [ ] 40. Prueba de papel 1:1 final.
- [ ] 41. Gerbers, taladros, BOM con LCSC, Pick & Place; revisar rotación en visor JLC.
