"""Diagrama de acomodo recomendado de la PCB del robot (vista superior, medidas aprox. en mm)."""
import sys
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.patches import Rectangle, Circle, FancyBboxPatch
from matplotlib.lines import Line2D

SALIDA = sys.argv[1]
P = 2.54  # paso de headers

# Colores
C_12V = "#d62728"
C_MOT = "#ff7f0e"
C_3V3 = "#2ca02c"
C_SIG = "#1f77b4"
C_ENC = "#9467bd"
C_PCB = "#1b5e20"
C_MOD = "#263238"

fig, ax = plt.subplots(figsize=(19, 10.5), dpi=200)
fig.patch.set_facecolor("white")

BW, BH = 110, 84  # placa

# ---------------- utilidades ----------------
def caja(x, y, w, h, fc, ec="black", lw=1.2, alpha=1.0, z=2, hatch=None, ls="-"):
    ax.add_patch(Rectangle((x, y), w, h, fc=fc, ec=ec, lw=lw, alpha=alpha, zorder=z, hatch=hatch, ls=ls))

def texto(x, y, s, size=7, color="black", ha="center", va="center", weight="normal", z=10, rot=0, bg=None):
    kw = dict(fontsize=size, color=color, ha=ha, va=va, weight=weight, zorder=z, rotation=rot)
    if bg:
        kw["bbox"] = dict(boxstyle="round,pad=0.15", fc=bg, ec="none", alpha=0.85)
    ax.text(x, y, s, **kw)

def pin(x, y, color="#c9a227", r=0.55, z=6, marcado=False):
    ax.add_patch(Circle((x, y), r, fc=color, ec="black", lw=0.4, zorder=z))
    if marcado:
        ax.add_patch(Circle((x, y), r + 0.45, fc="none", ec="#e53935", lw=1.0, zorder=z))

def pista(puntos, color, ancho_mm, z=4, ls="-", alpha=0.9):
    xs, ys = zip(*puntos)
    # ancho en puntos aproximado a la escala del dibujo
    ax.plot(xs, ys, color=color, lw=ancho_mm * 2.6, solid_capstyle="round", zorder=z, ls=ls, alpha=alpha)

def rat(puntos, color, z=3):
    xs, ys = zip(*puntos)
    ax.plot(xs, ys, color=color, lw=0.9, ls=(0, (3, 2)), zorder=z, alpha=0.9)

# ---------------- placa ----------------
caja(0, 0, BW, BH, fc="#2e7d32", ec="black", lw=2, alpha=0.18, z=0)
texto(BW / 2, BH + 2.2, "PCB robot — vista superior (Top) — acomodo recomendado  ·  placa ≈ 110 × 84 mm", 11, weight="bold")

# Zona sin cobre bajo la antena
KX0, KY0, KX1, KY1 = 51.2, 1.2, 62.5, 34.8
caja(KX0, KY0, KX1 - KX0, KY1 - KY0, fc="#fff59d", ec="#f9a825", lw=1.5, alpha=0.55, z=1, hatch="////")
texto(60.2, 18, "ZONA SIN COBRE (Top y Bottom)\nsin pistas, sin vías, sin plano", 5.6, color="#8d6e00", weight="bold", rot=90, bg="#fffde7")

# ---------------- U0 ESP32-DevKitC ----------------
EX, EY, EW, EH = 2.0, 4.0, 55.0, 28.0
caja(EX, EY, EW, EH, fc="#37474f", ec="black", lw=1.4, z=2)
caja(51.6, EY + 3, 5.4, EH - 6, fc="#cfd8dc", ec="#90a4ae", lw=0.8, z=3)  # antena
for i in range(6):
    ax.plot([52.3 + i * 0.8, 52.3 + i * 0.8], [EY + 5, EY + EH - 5], color="#b8860b", lw=0.8, zorder=4)
texto(54.3, EY + EH / 2, "ANTENA", 6, color="#37474f", rot=90, weight="bold")
caja(-1.2, 14, 5.2, 8, fc="#b0bec5", ec="black", lw=1, z=3)  # USB
texto(1.4, 18, "USB", 6, rot=90, weight="bold")
ax.annotate("Cable USB\na la laptop", xy=(-1.2, 18), xytext=(-12, 18), fontsize=7.5, ha="center", va="center",
            arrowprops=dict(arrowstyle="->", lw=1.2), zorder=10)
texto(27, EY + EH / 2 + 3.5, "U0  ESP32-DevKitC (38 pines)", 8.5, color="white", weight="bold")
texto(27, EY + EH / 2 - 0.5, "en headers hembra 2×1×19", 6.5, color="#eceff1")
texto(27, EY + EH / 2 - 3.6, "Medir distancia entre filas (25.4 o 22.86 mm)", 6, color="#ffcc80")

Y_TOP, Y_BOT = EY + 1.3 + 25.4, EY + 1.3

def esp_top(k):   # pines 1–19 (fila J2), pin 1 = 3V3 en el lado de la antena
    return 4.5 + (19 - k) * P, Y_TOP

def esp_bot(k):   # pines 20–38 (fila J3), pin 38 = GND en el lado de la antena
    return 4.5 + (k - 20) * P, Y_BOT

usados_top = {1: "3V3", 5: "IO34", 6: "IO35", 7: "IO32", 8: "IO33", 9: "IO25", 10: "IO26", 11: "IO27", 14: "GND"}
usados_bot = {23: "IO15", 24: "IO2", 26: "IO4", 32: "GND", 38: "GND"}
for k in range(1, 20):
    x, y = esp_top(k)
    pin(x, y, marcado=k in usados_top)
    if k in usados_top:
        texto(x, y - 2.2, f"{k}\n{usados_top[k]}", 4.6, color="white", z=11)
for k in range(20, 39):
    x, y = esp_bot(k)
    pin(x, y, marcado=k in usados_bot)
    if k in usados_bot:
        texto(x, y + 2.3, f"{usados_bot[k]}\n{k}", 4.6, color="white", z=11)
texto(EX + 1.5, Y_TOP + 1.6, "fila J2 (pines 1–19)", 5, color="#eceff1", ha="left")
texto(EX + 1.5, Y_BOT - 1.7, "fila J3 (pines 20–38)", 5, color="#eceff1", ha="left")

# ---------------- drivers ----------------
def drv(x0, y0, nombre, sub):
    w, h = 20.32, 15.24
    caja(x0, y0, w, h, fc="#1565c0", ec="black", lw=1.3, z=2)
    yb, yt = y0 + 1.27, y0 + 1.27 + 12.7
    abajo = ["EN", "M0", "M1", "M2", "RST", "SLP", "STEP", "DIR"]       # pines 1..8
    arriba = ["VMOT", "GNDm", "B2", "B1", "A1", "A2", "FLT", "GND"]     # pines 16..9
    pos = {}
    for i in range(8):
        x = x0 + 1.27 + i * P
        pin(x, yb)
        pin(x, yt)
        texto(x, yb + 1.6, abajo[i], 3.9, color="white")
        texto(x, yt - 1.6, arriba[i], 3.9, color="white")
        pos[abajo[i]] = (x, yb)
        pos[arriba[i]] = (x, yt)
    texto(x0 + w / 2, y0 + h / 2 + 0.6, nombre, 7.5, color="white", weight="bold")
    texto(x0 + w / 2, y0 + h / 2 - 2.2, sub, 5.5, color="#e3f2fd")
    # marca pin 1 y potenciómetro
    ax.add_patch(Circle((x0 + 1.27, yb), 1.05, fc="none", ec="#ffeb3b", lw=1.2, zorder=7))
    caja(x0 + w - 6.5, y0 + 5.5, 3.2, 3.2, fc="#bdbdbd", ec="black", lw=0.6, z=5)
    texto(x0 + w - 4.9, y0 + 4.5, "pot.", 4, color="white")
    return pos

U1 = drv(18.0, 42.0, "U1  DRV8825", "Motor Z (base)")
U2 = drv(46.0, 42.0, "U2  DRV8825", "Motor Y (brazo)")

# U3 TB6612 (ROB-14450), girada para que motor/VM queden arriba y señales abajo
UX, UY, UW, UH = 76.0, 40.0, 20.32, 20.32
caja(UX, UY, UW, UH, fc="#c62828", ec="black", lw=1.3, z=2)
u3_arr = ["GND", "B01", "B02", "A02", "A01", "GND", "VCC", "VM"]          # pines 8..1
u3_aba = ["GND", "PWMB", "BIN2", "BIN1", "STBY", "AIN1", "AIN2", "PWMA"]  # pines 9..16
U3 = {}
yb3, yt3 = UY + 2.54, UY + UH - 2.54
for i in range(8):
    x = UX + 1.27 + i * P
    pin(x, yb3)
    pin(x, yt3)
    texto(x, yb3 + 1.6, u3_aba[i], 3.7, color="white")
    texto(x, yt3 - 1.6, u3_arr[i], 3.7, color="white")
    U3["b_" + u3_aba[i]] = (x, yb3)
    U3["t_" + u3_arr[i]] = (x, yt3)
ax.add_patch(Circle((UX + 1.27 + 7 * P, yt3), 1.05, fc="none", ec="#ffeb3b", lw=1.2, zorder=7))
texto(UX + UW / 2, UY + UH / 2 + 1.2, "U3  ROB-14450", 7.5, color="white", weight="bold")
texto(UX + UW / 2, UY + UH / 2 - 1.6, "TB6612 · Garra", 5.5, color="#ffebee")
texto(UX + UW / 2, UY + UH / 2 - 4.0, "medir distancia entre filas", 4.8, color="#ffcc80")

# ---------------- conectores ----------------
def header(xs, y, etiquetas, nombre, color_cuerpo, arriba=True):
    x0 = min(xs) - 1.5
    caja(x0, y - 1.4, (max(xs) - min(xs)) + 3.0, 2.8, fc=color_cuerpo, ec="black", lw=1, z=3)
    for i, (x, e) in enumerate(zip(xs, etiquetas)):
        pin(x, y, color="#ffd54f" if i else "#ff5252")
        texto(x, y + (2.4 if arriba else -2.4), e, 4.6, weight="bold")
    texto(sum(xs) / len(xs), y + (5.0 if arriba else -5.0), nombre, 7, weight="bold")

PY = 69.0
p1x = [U1["B2"][0], U1["B1"][0], U1["A1"][0], U1["A2"][0]]   # posiciones físicas de P1 pin 1..4
header(p1x, PY, ["1 B2", "2 B1", "3 A2", "4 A1"], "P1 · Motor Z", "#424242")
p2x = [U2["B2"][0], U2["B1"][0], U2["A1"][0], U2["A2"][0]]
header(p2x, PY, ["1 B2", "2 B1", "3 A2", "4 A1"], "P2 · Motor Y", "#424242")
J2Y = 70.0
j2x = [79.8 + i * P for i in range(6)]
header(j2x, J2Y, ["1\nM2", "2\nGND", "3\nB", "4\nA", "5\n3V3", "6\nM1"], "J2 · JGA + encoder (hembra 1×6)", "#5d4037")

# J1 bornera
caja(0.6, 69.5, 8.2, 12.5, fc="#43a047", ec="black", lw=1.2, z=3)
pin(4.7, 78.5, color="#ff5252", r=0.9)
pin(4.7, 73.42, r=0.9)
texto(4.7, 80.7, "+12V", 5.5, weight="bold", color="white")
texto(4.7, 71.4, "GND", 5.5, weight="bold", color="white")
texto(4.7, 67.5, "J1  12 V MÁX", 6.5, weight="bold")
texto(4.7, 65.4, "GND de J1 al plano (2+ vías)", 4.4, color="#424242")

# D1
caja(9.8, 76.2, 6.8, 4.6, fc="#212121", ec="black", lw=1, z=3)
caja(15.6, 76.2, 1.0, 4.6, fc="#e0e0e0", ec="none", z=4)
texto(12.6, 78.5, "D1", 6, color="white", weight="bold")
texto(13.2, 82.4, "SS54 (cátodo →)", 5)

# C1
ax.add_patch(Circle((6.3, 58.5), 4.6, fc="#455a64", ec="black", lw=1.2, zorder=3))
texto(6.3, 59.5, "C1", 7, color="white", weight="bold")
texto(6.3, 57.2, "470µF", 5, color="white")
texto(3.0, 62.0, "+", 8, color="white", weight="bold")

# C2/C3, C4/C5 pegados a VMOT/GNDm
def cap_drv(pos, ncap_e, ncap_c):
    vx, vy = pos["VMOT"]
    gx, gy = pos["GNDm"]
    ax.add_patch(Rectangle((vx - 7.6, vy + 2.4), 6.6, 6.6, fc="#455a64", ec="black", lw=1.1, zorder=3))
    texto(vx - 4.3, vy + 6.2, ncap_e, 6.5, color="white", weight="bold")
    texto(vx - 4.3, vy + 4.0, "100µF", 4.6, color="white")
    texto(vx - 6.8, vy + 8.2, "+", 7, color="white", weight="bold")
    caja((vx + gx) / 2 - 0.9, vy + 2.2, 1.8, 1.1, fc="#a1887f", ec="black", lw=0.6, z=5)
    texto((vx + gx) / 2, vy + 4.3, ncap_c, 5.2, weight="bold")

cap_drv(U1, "C2", "C3")
cap_drv(U2, "C4", "C5")

# Resistencias 0805
def res(x, y, nombre, rot=False):
    w, h = (1.25, 2.0) if rot else (2.0, 1.25)
    caja(x - w / 2, y - h / 2, w, h, fc="#8d6e63", ec="black", lw=0.6, z=5)
    texto(x + (1.9 if rot else 0), y + (0 if rot else 1.6), nombre, 5.2, weight="bold", ha="left" if rot else "center")

res(15.6, U1["EN"][1] + 0.8, "R2", rot=True)
texto(13.2, U1["EN"][1] + 3.6, "EN_U1↔3.3V", 4.2, color="#4e342e")
res(U3["b_STBY"][0] - 2.2, U3["b_STBY"][1] - 3.0, "R1", rot=True)
res(99.6, 66.5, "R3", rot=True)
res(99.6, 62.0, "R4", rot=True)
texto(106.8, 58.2, "R3/R4:\nencoder\n↔ 3.3V", 4.2, color="#4e342e", ha="center")

# ---------------- pistas de potencia (sugeridas) ----------------
BUS_Y = 78.5
pista([(4.7, 78.5), (9.8, 78.5)], C_12V, 2.0)                       # J1 -> D1 ánodo
pista([(16.6, BUS_Y), (U3["t_VM"][0] + 3.5, BUS_Y)], C_12V, 2.0)     # bus 12V VM
pista([(16.6, BUS_Y), (11.2, 74.6), (9.3, 62.6)], C_12V, 1.5)  # a C1
for pos in (U1, U2):
    vx, vy = pos["VMOT"]
    pista([(vx, vy), (vx, BUS_Y)], C_12V, 1.5)
vmx, vmy = U3["t_VM"]
pista([(vmx, vmy), (vmx + 3.5, vmy + 3.5), (vmx + 3.5, BUS_Y)], C_12V, 1.5)
texto(60, BUS_Y + 1.8, "12V VM — 2.0 mm (o polígono)", 6, color=C_12V, weight="bold", bg="white")

# Salidas a motores. P1/P2: pin1 B2, pin2 B1, pin3 A2, pin4 A1 → A1 y A2 se cruzan (una de las dos por Bottom con vías)
for pos, xs in ((U1, p1x), (U2, p2x)):
    for nombre, xc in (("B2", xs[0]), ("B1", xs[1])):
        x, y = pos[nombre]
        pista([(x, y), (xc, PY)], C_MOT, 1.0)
    xa1, ya1 = pos["A1"]
    xa2, ya2 = pos["A2"]
    pista([(xa1, ya1), (xa1, 62.0), (xs[3], 64.5), (xs[3], PY)], C_MOT, 1.0)              # A1 → pin 4 (Top)
    pista([(xa2, ya2), (xa2, 62.0), (xs[2], 64.5), (xs[2], PY)], C_MOT, 1.0, ls=(0, (2, 1)), alpha=0.6)  # A2 → pin 3 (Bottom)
    for vx, vy in ((xa2, 61.2), (xs[2], 65.3)):
        ax.add_patch(Circle((vx, vy), 0.75, fc="white", ec="black", lw=0.7, zorder=8))
    texto(xs[3] + 3.4, 63.4, "A1→pin 4\nA2→pin 3\n(se cruzan:\n2 vías)", 4.3, color="#e65100", ha="left", bg="white")
a02 = U3["t_A02"]; a01 = U3["t_A01"]
pista([a02, (a02[0], 64.2), (j2x[0], 64.2), (j2x[0], J2Y)], C_MOT, 1.0)
pista([a01, (a01[0], 62.6), (j2x[5], 62.6), (j2x[5], J2Y)], C_MOT, 1.0)
texto(j2x[2] + 1.3, 66.6, "pines 2–5 de J2 bajan con vía\n(GND al plano, A/B y 3V3 por Bottom)", 4.2, color="#4e342e", bg="white")

# 3.3V (riel por el canal entre el ESP32 y los drivers, por ENCIMA de la zona sin cobre)
R3V = 35.7
x1, y1 = esp_top(1)
pista([(x1, y1), (x1, R3V)], C_3V3, 0.5)
pista([(13.6, R3V), (104.5, R3V)], C_3V3, 0.5)
pista([(13.6, R3V), (13.6, U1["EN"][1] + 0.8), (14.9, U1["EN"][1] + 0.8)], C_3V3, 0.5)   # a R2
for pos in (U1, U2):
    for nm in ("M2", "RST", "SLP"):
        x, y = pos[nm]
        pista([(x, R3V), (x, y)], C_3V3, 0.5)
pista([(104.5, R3V), (104.5, 73.8), (j2x[4], 73.8), (j2x[4], J2Y)], C_3V3, 0.5)          # J2 pin 5
pista([(104.5, 66.5), (100.3, 66.5)], C_3V3, 0.5)                                          # R3
pista([(104.5, 62.0), (100.3, 62.0)], C_3V3, 0.5)                                          # R4
vcc = U3["t_VCC"]
# U3 VCC: cruza la pista de 12V de VM → este tramo va por Bottom con 2 vías
pista([(104.5, 64.2), (vcc[0] + 2.2, 64.2), (vcc[0] + 2.2, vcc[1] + 1.2), (vcc[0], vcc[1])], C_3V3, 0.5,
      ls=(0, (2, 1)), alpha=0.75)
for vx, vy in ((102.6, 64.2), (vcc[0] + 2.2, vcc[1] + 1.2)):
    ax.add_patch(Circle((vx, vy), 0.7, fc="white", ec="black", lw=0.7, zorder=8))
texto(101.0, 60.0, "3.3V→VCC\npor Bottom\n(2 vías)", 4.2, color="#1b5e20", bg="white")
r1 = (U3["b_STBY"][0] - 2.2, U3["b_STBY"][1] - 3.0)
pista([(r1[0], R3V), (r1[0], r1[1] - 1.0)], C_3V3, 0.5)                                     # R1
texto(66, R3V - 1.5, "3.3V — 0.5 mm", 5.5, color=C_3V3, weight="bold", bg="white")

# ---------------- señales (ratsnest, ruta libre 0.3 mm) ----------------
def sig(k, destino, y_canal, col=C_SIG):
    x0, y0 = esp_top(k)
    rat([(x0, y0), (x0, y_canal), (destino[0], y_canal), destino], col)

sig(8, U1["EN"], 40.0)
sig(10, U1["STEP"], 40.5)
sig(9, U1["DIR"], 41.0)
sig(11, U2["DIR"], 39.4)
sig(7, U2["STEP"], 41.6)
texto(7.5, 39.2, "STEP / DIR / EN\nde U1 y U2", 4.4, color=C_SIG, bg="white")
# Garra: sale de la fila inferior, cruza por debajo del módulo (Bottom) y sube entre pines del ESP32
garra = ((26, "AIN1", 41.33, 19.6, 38.9), (24, "AIN2", 43.87, 18.4, 38.3), (23, "PWMA", 46.41, 17.2, 37.7))
for k, nm, gap_x, y_bajo, y_canal in garra:
    xb, yb = esp_bot(k)
    tx, ty = U3["b_" + nm]
    rat([(xb, yb), (xb, y_bajo), (gap_x, y_bajo), (gap_x, y_canal), (tx, y_canal), (tx, ty)], "#00838f")
texto(27, 9.6, "IO4 / IO2 / IO15 → U3 (AIN1 / AIN2 / PWMA): por Bottom entre las filas del ESP32,\n"
      "subir entre pines (fuera de la zona de la antena)", 4.8, color="#006064", bg="white")
# Encoder: J2 → GPIO; R3/R4 cuelgan de la línea hacia 3.3V
rat([(j2x[3], J2Y), (j2x[3], 72.6), (98.2, 72.6), (98.2, 66.5), (98.9, 66.5)], C_ENC)   # A → R3
rat([(j2x[2], J2Y), (j2x[2], 73.2), (97.4, 73.2), (97.4, 62.0), (98.9, 62.0)], C_ENC)   # B → R4
rat([(98.2, 66.5), (98.2, 36.6), (esp_top(5)[0], 36.6), esp_top(5)], C_ENC)             # A → IO34
rat([(97.4, 62.0), (97.4, 37.1), (esp_top(6)[0], 37.1), esp_top(6)], C_ENC)             # B → IO35
texto(72, 33.6, "Encoder A → IO34 · B → IO35", 4.8, color=C_ENC, bg="white")

# ---------------- leyenda y notas ----------------
NX = 116
caja(NX - 2, -1, 66, BH + 4, fc="#fafafa", ec="#bdbdbd", lw=1, z=0)
texto(NX, BH + 0.5, "Leyenda", 10, ha="left", weight="bold")
ley = [
    (C_12V, 2.0, "-", "12 V / 12V VM — 2.0 mm (ramas a drivers 1.5 mm)"),
    (C_MOT, 1.0, "-", "Salidas a motores — 1.0 mm"),
    (C_3V3, 0.5, "-", "3.3V — 0.5 mm"),
    (C_SIG, 0.35, "--", "Señales STEP / DIR / EN — 0.3 mm (ruta libre)"),
    ("#00838f", 0.35, "--", "Señales garra (IO4 / IO2 / IO15) — 0.3 mm"),
    (C_ENC, 0.35, "--", "Encoder (IO34 / IO35) — 0.3 mm"),
]
yy = BH - 4
for col, w, ls, desc in ley:
    ax.add_line(Line2D([NX, NX + 7], [yy, yy], color=col, lw=max(w * 2.6, 1.0), ls=ls, zorder=5))
    texto(NX + 8.5, yy, desc, 7, ha="left")
    yy -= 3.6
caja(NX, yy - 1.2, 7, 2.4, fc="#fff59d", ec="#f9a825", hatch="////", alpha=0.7, z=4)
texto(NX + 8.5, yy, "Zona sin cobre bajo la antena (Top y Bottom)", 7, ha="left")
yy -= 3.6
ax.add_patch(Circle((NX + 3.5, yy), 1.0, fc="none", ec="#ffeb3b", lw=1.5, zorder=5))
caja(NX + 2.5, yy - 0.6, 2, 1.2, fc="#1565c0", ec="none", z=4, alpha=0.4)
texto(NX + 8.5, yy, "Pin 1 del módulo (marcar en serigrafía)", 7, ha="left")
yy -= 3.6
pin(NX + 3.5, yy, color="#ff5252", r=0.8)
texto(NX + 8.5, yy, "Pin 1 del conector", 7, ha="left")
yy -= 3.6
ax.add_patch(Circle((NX + 3.5, yy), 0.8, fc="white", ec="black", lw=0.8, zorder=5))
texto(NX + 8.5, yy, "Vía (cambio de capa). Pista de potencia punteada = tramo por Bottom", 7, ha="left")
yy -= 4.2
texto(NX, yy, "Cruces: 12V y motores siempre en Top (excepto A2 en P1/P2).\n"
      "3.3V y señales pueden pasar a Bottom con vías donde se crucen.", 6.6, ha="left", color="#0d47a1",
      weight="bold")

yy -= 5
texto(NX, yy, "Orden de trabajo", 10, ha="left", weight="bold")
notas = [
    "1. Colocar: conectores al borde; USB del ESP32 al borde;",
    "    antena hacia adentro con zona sin cobre.",
    "2. D1 y C1 pegados a J1. C2/C3 y C4/C5 a < 5 mm de",
    "    VMOT/GNDm de cada DRV8825 (el de 100 nF más cerca).",
    "3. Rutear 12 V en 'árbol' desde D1/C1 hacia cada driver.",
    "4. Rutear salidas a P1, P2 y J2 cortas y directas.",
    "5. Plano GND en Bottom en toda la placa (menos la antena);",
    "    pines GND de potencia con 2+ vías.",
    "6. Rutear 3.3V: RST + SLP + M2 de U1/U2, U3 VCC, J2-5, R1–R4.",
    "7. Rutear señales (0.3 mm). U0 pin 12 (IO14) sin conectar.",
    "8. Serigrafía: '12 V MÁX', 'P1 = Z BASE', 'P2 = Y BRAZO',",
    "    J2 'M2 GND B A 3V3 M1', '+' en C1/C2/C4, cátodo de D1.",
    "9. DRC + prueba de papel 1:1 con los módulos reales.",
]
yy -= 3.4
for n in notas:
    texto(NX, yy, n, 6.6, ha="left")
    yy -= 2.7
yy -= 1.2
texto(NX, yy, "Esquema orientativo: posiciones y medidas aproximadas.\nLas huellas reales mandan (medir módulos, imprimir 1:1).\n"
      "Señales punteadas = qué pines se unen, no la ruta exacta.", 6.2, ha="left", color="#b71c1c", va="top")

ax.set_xlim(-16, NX + 66)
ax.set_ylim(-2.5, BH + 4.5)
ax.set_aspect("equal")
ax.axis("off")
plt.tight_layout()
plt.savefig(SALIDA, dpi=200, pil_kwargs={"quality": 95})
print("ok", SALIDA)
