# Descripción de Conexiones de Esquemático Electrónico (Entrada para IA)

Este documento contiene la extracción detallada de componentes, señales, redes (nets) y conexiones del diagrama esquemático para su análisis automatizado.

## 1. Definición de Componentes Principales

* **U0**: Microcontrolador ESP32-DEVKITC (38 pines).

* **U1**: Controlador de motor a pasos `DRV8825_STEPPER_MOTOR_DRIVER_CARRIER`.

* **U2**: Controlador de motor a pasos `DRV8825_STEPPER_MOTOR_DRIVER_CARRIER`.

* **U3**: Controlador de motores DC/Pasos `ROB-14450` (Driver doble puente H tipo TB6612FNG o similar).

* **P1**: Conector de 4 pines (`TSW-104-08-L-S`) para motor a pasos 1.

* **P2**: Conector de 4 pines (`TSW-104-08-L-S`) para motor a pasos 2.

* **P3**: Conector de 6 pines (`TSW-106-23-F-S`) para interfaz/sensores/encoders adicionales.

* **J1**: Terminal de bloques de 2 pines (`1729128`) para alimentación principal de 12V.

* **D1**: Diodo Schottky (`SS54FSH`) para protección contra inversión de polaridad.

* **C1**: Capacitor electrolítico (`UCL1V471MNL1GS`, $470\mu\text{F} / 35\text{V}$).

* **R1**: Resistor SMD 10k $\Omega$ (`CRGCQ0805J10K`).

## 2. Redes de Alimentación y Tierra (Power Nets)

1. **`12V`**:

   * Conectado a **J1 Pin 1**.

   * Conectado al **Ánodo de D1**.

2. **`12V VM`** (Línea principal filtrada de potencia):

   * Conectado al **Cátodo de D1**.

   * Conectado a **C1 Pin 1 (+)**.

   * Conectado a **U1 Pin 16 (VMOT)**.

   * Conectado a **U2 Pin 16 (VMOT)**.

   * Conectado a **U3 Pin 1 (VM)**.

3. **`3.3V`** (Línea lógica principal de 3.3V):

   * Conectado a **U0 Pin 1 (3V3)**.

   * Conectado a **U3 Pin 2 (VCC)**.

   * Conectado a **P3 Pin 2**.

   * Conectado a **R1 Pin 1**.

4. **`GND`**:

   * Conectado a **J1 Pin 2**.

   * Conectado a **C1 Pin 2 (-)**.

   * Conectado a **U0 Pin 14 (GND1)**, **Pin 32 (GND2)**, **Pin 38 (GND3)**.

   * Conectado a **U1 Pin 9 (GND)**, **Pin 15 (GND_MOT)**.

   * Conectado a **U2 Pin 9 (GND)**, **Pin 15 (GND_MOT)**.

   * Conectado a **U3 Pin 3 (GND)**, **Pin 8 (GND)**, **Pin 9 (GND)**.

   * Conectado a **P3 Pin 5**.

## 3. Conexiones por Módulo

### 3.1. Microcontrolador ESP32 (U0)

* **Pin 1 (3V3)**: Red `3.3V`.

* **Pin 5 (IO34)**: Red `Pin3 JGA`.

* **Pin 6 (IO35)**: Red `Pin4 JGA`.

* **Pin 9 (IO25)**: Red `DIR_U1`.

* **Pin 10 (IO26)**: Red `STEP_U1`.

* **Pin 11 (IO27)**: Red `DIR_U2`.

* **Pin 12 (IO14)**: Red `STEP_U2`.

* **Pin 14 (GND1)**: Red `GND`.

* **Pin 23 (PWM JGA / IO15 u otro pin)**: Red `PWM JGA`. *(Nota: La etiqueta apunta al área de pines IO15/SD2)*.

* **Pin 24 (IO2)**: Red `AI_2_U3`.

* **Pin 26 (IO4)**: Red `AI_1_U3`.

* **Pin 32 (GND2)**: Red `GND`.

* **Pin 38 (GND3)**: Red `GND`.

* **Pines con marca 'X' (No Conectados/NC)**: 2(EN), 3(SENSOR_VP), 4(SENSOR_VN), 7(IO32), 8(IO33), 13(IO12), 15(IO13), 16(SD2), 17(SD3), 18(CMD), 19(EXT_5V), 20(CLK), 21(SD0), 22(SD1), 25(IO0),27(IO16), 28(IO17), 29(IO5), 30(IO18), 31(IO19), 33(IO21), 34(RXD0), 35(TXD0), 36(IO22), 37 (IO23).

### 3.2. Driver de Motor a Pasos 1 (U1 - DRV8825)

* **Pin 7 (STEP)**: Red `STEP_U1` (viene de U0 Pin 10 / IO26).

* **Pin 8 (DIR)**: Red `DIR_U1` (viene de U0 Pin 9 / IO25).

* **Pin 9 (GND)**: Red `GND`.

* **Pin 11 (A2)**: Red `Puerto2 U1` $\rightarrow$ Conectado a **P1 Pin 3**.

* **Pin 12 (A1)**: Red `Puerto1 U1` $\rightarrow$ Conectado a **P1 Pin 4**.

* **Pin 13 (B1)**: Red `Puerto3 U1` $\rightarrow$ Conectado a **P1 Pin 2**.

* **Pin 14 (B2)**: Red `Puerto4 U1` $\rightarrow$ Conectado a **P1 Pin 1**.

* **Pin 15 (GND_MOT)**: Red `GND`.

* **Pin 16 (VMOT)**: Red `12V VM`.

* Pin 5 (Reset): Conectado a Pin 6 (Sleep).

* **Pines Flotantes sin señal de activación (Revisar errores)**: 1 (EN), 2 (M0), 3 (M1), 4 (M2), 10 (FLT) marcados con 'X'.

### 3.3. Driver de Motor a Pasos 2 (U2 - DRV8825)

* **Pin 7 (STEP)**: Red `STEP_U2` (viene de U0 Pin 12 / IO14).

* **Pin 8 (DIR)**: Red `DIR_U2` (viene de U0 Pin 11 / IO27).

* **Pin 9 (GND)**: Red `GND`.

* **Pin 11 (A2)**: Red `Puerto2 U2` $\rightarrow$ Conectado a **P2 Pin 3**.

* **Pin 12 (A1)**: Red `Puerto1 U2` $\rightarrow$ Conectado a **P2 Pin 4**.

* **Pin 13 (B1)**: Red `Puerto3 U2` $\rightarrow$ Conectado a **P2 Pin 2**.

* **Pin 14 (B2)**: Red `Puerto4 U2` $\rightarrow$ Conectado a **P2 Pin 1**.

* **Pin 15 (GND_MOT)**: Red `GND`.

* **Pin 16 (VMOT)**: Red `12V VM`.

* Pin 5 (Reset): Conectado a Pin 6 (Sleep).

* **Pines desconectados**: 1 (EN), 2 (M0), 3 (M1), 4 (M2), 10 (FLT).

### 3.4. Driver DC / Motor A/B (U3 - ROB-14450)

* **Pin 1 (VM)**: Red `12V VM`.

* **Pin 2 (VCC)**: Red `3.3V`.

* **Pin 3, 8, 9 (GND)**: Red `GND`.

* **Pin 4 (A01)**: Red `Puerto1 U3` $\rightarrow$ Conectado a **P3 Pin 1**.

* **Pin 5 (A02)**: Red `Puerto2 U3` $\rightarrow$ Conectado a **P3 Pin 6**.

* **Pin 6 (B02), Pin 7 (B01)**: Marcados con 'X' (No Usados).

* **Pin 10 (PWMB)**: marcado con X

* **Pin 13 (STBY)**: Red `STBY U3` (Conectado al Pin 2 de R1 en pull-up a 3.3V).

* **Pin 14 (AI1)**: Red `AI_1_U3` (viene de U0 Pin 26 / IO4).

* **Pin 15 (AI2)**: Red `AI_2_U3` (viene de U0 Pin 24 / IO2).

* Pin 16 (PWMA): Red PWM JGA (viene de Pin 23 / IO15).

### 3.5. Interfaz Externa (P3)

* **Pin 1**: Red `Puerto1 U3` (Salida motor A01 de U3).

* **Pin 2**: Red `3.3V` (viene de 3V3 de U0).

* **Pin 3**: Red `Pin4 JGA` (Conectado a U0 Pin 7 / IO35).

* **Pin 4**: Red `Pin3 JGA` (Conectado a U0 Pin 6 / IO34).

* **Pin 5**: Red `GND`.

* **Pin 6**: Red `Puerto2 U3` (Salida motor A02 de U3).