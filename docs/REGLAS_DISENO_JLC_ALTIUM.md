# Reglas de diseño JLCPCB → Altium (PCB del robot)

**Fecha:** 2026-10-24. Fuente de los mínimos: https://jlcpcb.com/capabilities/pcb-capabilities (2 capas, FR-4 1.6 mm, cobre 1 oz).
Valor "para tu placa" = con margen sobre el mínimo de JLC.

## Net Classes (Design → Classes → Net Classes)

| Clase | Redes |
|---|---|
| `POTENCIA` | `12V`, `12V VM`, `GND` |
| `MOTOR` | `Puerto1..4 U1`, `Puerto1..4 U2`, `Puerto1 U3`, `Puerto2 U3` |
| `ALIM_3V3` | `3.3V` |

En cada categoría, las reglas específicas deben tener **mayor prioridad** que la regla general (*All*) — botón **Priorities**.

## Reglas (Design → Rules)

| # | Regla | Mínimo JLC | Valor para la placa | Dónde en Altium |
|---|---|---|---|---|
| 1 | Ancho señales | 0.10 mm | 0.3 mm (mín 0.15, máx 0.5) | Routing → Width (All) |
| 2 | Ancho 3.3V | 0.10 mm | 0.5 mm (mín 0.4, máx 1.0) | Routing → Width (ALIM_3V3) |
| 3 | Ancho motores | 0.10 mm | 1.0 mm (mín 0.8, máx 2.0) | Routing → Width (MOTOR) |
| 4 | Ancho 12V / GND | 0.10 mm | 2.0 mm (mín 1.5, máx 3.0) | Routing → Width (POTENCIA) |
| 5 | Separación general | 0.10 mm | 0.2 mm | Electrical → Clearance (All) |
| 6 | Separación 12V/motores | 0.10 mm | 0.3 mm | Electrical → Clearance (POTENCIA/MOTOR vs All) |
| 7 | Vía señal | 0.15 / 0.25 mm | 0.3 / 0.6 mm | Routing → Routing Via Style (All) |
| 8 | Vía potencia | 0.15 / 0.25 mm | 0.4 / 0.8 mm | Routing Via Style (POTENCIA/MOTOR) |
| 9 | Taladro mínimo | 0.15 mm | 0.3 mm | Manufacturing → Hole Size |
| 10 | Taladro máximo | 6.3 mm | 6.3 mm | Manufacturing → Hole Size |
| 11 | Anillo en pads PTH | 0.18 mm (0.25 recomendado) | 0.25 mm | Manufacturing → Minimum Annular Ring (IsPad) |
| 12 | Anillo en vías | 0.05 mm | 0.15 mm | Manufacturing → Minimum Annular Ring (IsVia) |
| 13 | Agujero a agujero | 0.45 mm pad / 0.2 mm vía | 0.5 mm | Manufacturing → Hole To Hole Clearance |
| 14 | Cobre al borde | 0.2 mm | 0.3 mm | Manufacturing → Board Outline Clearance |
| 15 | Serigrafía: línea | 0.15 mm | 0.15 mm | Top Overlay |
| 16 | Serigrafía: texto | 1.0 mm alto | 1.2 mm alto, 0.15 grosor | Propiedades del texto |
| 17 | Serigrafía a pad | 0.15 mm | 0.15 mm | Manufacturing → Silk To Solder Mask Clearance |
| 18 | Serigrafía a serigrafía | — | 0.15 mm | Manufacturing → Silk To Silk Clearance |
| 19 | Puente de máscara | 0.10 mm (verde) | 0.1 mm | Manufacturing → Minimum Solder Mask Sliver |
| 20 | Expansión de máscara | 1:1 | 0.05 mm | Mask → Solder Mask Expansion |

Otras configuraciones:
- Plane → Polygon Connect Style (GND): Relief, 4 conductores de 0.5 mm; Direct Connect opcional para J1, C1 y pines 15 de los DRV8825.
- Preferences → PCB Editor → Interactive Routing: Track Width Mode y Via Size Mode = **Rule Preferred**.

## Agujeros de componentes soldados a mano

Tolerancia de taladro JLC: +0.13 / −0.08 mm.

| Componente | Taladro | Pad |
|---|---|---|
| Headers 2.54 mm (módulos, P1, P2, J2) | 1.0 mm (nunca < 0.9) | 1.7 mm |
| Bornera J1 Phoenix 1729128 | 1.3 mm (verificar huella del fabricante) | 2.3–2.5 mm |

## Opciones de pedido

2 capas · FR-4 1.6 mm · cobre 1 oz · HASL sin plomo · máscara verde · PCBA Economic, solo Top · 5 placas.

## Ahorro

- Precio mínimo de JLC para placas ≤ 100 × 100 mm; el diagrama de acomodo mide ≈ 110 × 84 mm → intentar compactar a ≤ 100 mm y comparar cotización.
- Vías ≥ 0.3 mm de taladro (más chicas pueden costar extra).

## Antes de pedir

- DRC sin errores (Tools → Design Rule Check).
- Visor de Gerbers de JLC: agujeros, serigrafía, zona sin cobre de la antena.
- Vista previa de ensamblado: rotación de C1, C2, C4, D1.
