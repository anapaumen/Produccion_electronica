> ⚠️ **Nota (2026-10-24):** este md tiene errores. Manda el esquemático de KiCad (captura `Pictures\i2.jpeg`).
> - **R1 va de FLEX a PWR_GND** (aquí dice +3.3V, y es incorrecto).
> - Correcciones hechas por la usuaria: J4 pin 2 → PWR_GND; J4 pin 1 → SW1 pin 3; SW1 pin 1 sin conectar; R1 = 47 kΩ.
> - **Numeración:** J5 tiene el pin 1 (EN) del lado de la antena y J6 tiene el pin 1 (3V3) del lado del USB. Corren en sentidos opuestos; revisarlo en la huella.

# Descripción de Conexiones de Esquemático Electrónico (Entrada para IA)

Este documento contiene la extracción detallada de componentes, señales, redes (nets) y conexiones del diagrama esquemático para su análisis automatizado.

## 1\. Definición de Componentes Principales

* **J1**: Conector de 7 pines (`Conn_01x07`) destinado a la pantalla (PANTALLA).  
* **J2**: Conector de 8 pines (`Conn_01x08`) destinado al módulo inercial/sensor (MPU).  
* **J3**: Conector de 2 pines (`Conn_01x02`) para interfaz/sensor flex externo.  
* **J4**: Conector de 2 pines (`Conn_01x02`) para entrada de alimentación o interruptor externo.  
* **J5**: Conector de 15 pines (`Conn_01x15`) \- Para conectar la tira de pines macho izquierda de la esp32.  
* **J6**: Conector de 15 pines (`Conn_01x15`) \- Para conectar la tira de pines macho derecha de la esp32.  
* **SW1**: Interruptor conmutador SPDT (`SW_SPDT`) para selección de estado/alimentación.  
* **SW2**: Pulsador momentáneo (`SW_Push`) para entrada de usuario (`BTN_IZQ`).  
* **SW3**: Pulsador momentáneo (`SW_Push`) para entrada de usuario (`BTN_D`).  
* **SW4**: Pulsador momentáneo (`SW_Push`) para entrada de usuario (`BTN_RUEDA`).  
* **SW5**: Pulsador momentáneo (`SW_Push`) para entrada de usuario o reset (`PWR_FLAG`).  
* **R1**: Resistor de 10kOhms para configuración de Pull-Up en la señal `FLEX`.  
* **C1**: Capacitor electrolítico de 470microfarads para filtrado/desacople de la línea de 3.3V.

## 2\. Redes de Alimentación y Tierra (Power Nets)

1. **`+3.3V` / `VCC`** (Línea principal de alimentación de 3.3V):

   * Conectado a **J1 Pin 2** (VCC) y **J1 Pin 7** (BLK).  
   * Conectado a **J2 Pin 8** (VCC / PWR\_FLAG).  
   * Conectado a **J6 Pin 1**.  
   * Conectado a **J3** **Pin** **1**.  
   * Conectado a **C1 Pin 1 (+)**.  
2. **`PWR_GND`** (Línea de referencia a tierra):

   * Conectado a **J1 Pin 1**.  
   * Conectado a **J2 Pin 7**.  
   * Conectado a **J5 Pin 14**&nbsp;  
   * Conectado a **J6 Pin 2**.  
   * Conectado a **SW2 Pin 2**.  
   * Conectado a **SW3 Pin 2**.  
   * Conectado a **SW4 Pin 2**.  
   * Conectado a **SW5 Pin 1**.  
   * Conectado a **C1 Pin 2 (-)**.

## 3\. Conexiones por Módulo

### 3.1. Módulo de Pantalla (J1 \- PANTALLA)

* **Pin 1**: Red `PWR_GND`.  
* **Pin 2 (VCC)**: Red `+3.3V`.  
* **Pin 3 (SCK)**: Red `SCK` $\rightarrow$ Conectado a **J6 Pin 9**.  
* **Pin 4 (SDA)**: Red `SDA` $\rightarrow$ Conectado a **J6 Pin 8**.  
* **Pin 5 (RES)**: Red `RES` $\rightarrow$ Conectado a **J6 Pin 7**.  
* **Pin 6 (DC)**: Red `DC` $\rightarrow$ Conectado a **J6 Pin 6**.  
* **Pin 7 (BLK)**: Red `+3.3V`.

### 3.2. Módulo MPU / Sensor Inercial (J2 \- MPU)

* **Pin 5 (SDA\_MPU)**: Red `SDA_MPU` $\rightarrow$ Conectado a **J6 Pin 11**.  
* **Pin 6 (SCL\_MPU)**: Red `SCL_MPU` $\rightarrow$ Conectado a **J6 Pin 14**.  
* **Pin 7**: Red `PWR_GND`.  
* **Pin 8**: Red `+3.3V` y a `PWR_FLAG`.  
* **Pines marcados con 'X' (No Conectados/NC)**: Pin 1, Pin 2, Pin 3, Pin 4\.

### 3.3. Interfaz de Botones y Switch (SW1 \- SW5)

* **SW1 (SW\_SPDT)**:  
  * **Pin 1**: Conectado a **J4 Pin** **2**.  
  * **Pin 2**: Conectado a Pin 15 de J5  
  * **Pin 3**: Conectado a **J4 Pin** **1**.  
* **SW2 (SW\_Push)** (Es el click izquierdo del mouse):  
  * **Pin 1**: Red `BTN_IZQ` $\rightarrow$ Conectado a **J5 Pin 6**.  
  * **Pin 2**: Red `PWR_GND`.  
* **SW3 (SW\_Push)** (Es el click derecho del mouse:  
  * **Pin 1**: Red `BTN_D` $\rightarrow$ Conectado a **J5 Pin 7**.  
  * **Pin 2**: Red `PWR_GND`.  
* **SW4 (SW\_Push)** (Simula el click de la rueda del mouse):  
  * **Pin 1**: Red `BTN_RUEDA` $\rightarrow$ Conectado a **J5 Pin 8**.  
  * **Pin 2**: Red `PWR_GND`.  
* **SW5 (SW\_Push)**:  
  * **Pin 1**: Red `PWR_GND`.  
  * **Pin 2**: Conectado a **J5 Pin 9\.**

### 3.4. Conector de Sensor Flex / Interfaz Externa (J3, R1)

* **J3 Pin 1**: Red `+3.3V`.  
* **J3 Pin 2**: Conectado a R1  y a FLEX  (Pin 4 de J5)  
* **R1 (10k)**:  
  * **Pin 1**: Red `+3.3V`.  
  * **Pin 2**: Conectado a **J3 Pin 2**.

### 3.5. Interfaz Adaptadora / Headers Principales (J5 y J6)

#### **J5 (Conn\_01x15 \- Lado Izquierdo)**

* **Pin 4**: Red `FLEX` (viene de **J3 Pin 2** / **R1 Pin 2**).  
* **Pin 6**: Red `BTN_IZQ` (viene de **SW2 Pin 1**).  
* **Pin 7**: Red `BTN_D` (viene de **SW3 Pin 1**).  
* **Pin 8**: Red `BTN_RUEDA` (viene de **SW4 Pin 1**).  
* **Pin 9**: Conectado a  SW5 (SW\_Push)  
* **Pin 14**: Red `PWR_GND`.  
* **Pin 15**: Conectado a SW1 (SW\_SPDT)  
* **Pines marcados con 'X' (No Conectados/NC)**: Pin 1, Pin 2, Pin 3, Pin 5, Pin 10, Pin 11, Pin 12, Pin 13\.

#### **J6 (Conn\_01x15 \- Lado Derecho)**

* **Pin 1**: Red `+3.3V`.  
* **Pin 2**: Red `PWR_GND`.  
* **Pin 6**: Red `DC` (hacia **J1 Pin 6**).  
* **Pin 7**: Red `RES` (hacia **J1 Pin 5**).  
* **Pin 8**: Red `SDA` (hacia **J1 Pin 4**).  
* **Pin 9**: Red `SCK` (hacia **J1 Pin 3**).  
* **Pin 11**: Red `SDA_MPU` (hacia **J2 Pin 5**).  
* **Pin 14**: Red `SCL_MPU` (hacia **J2 Pin 6**).  
* **Pines marcados con 'X' (No Conectados/NC)**: Pin 3, Pin 4, Pin 5, Pin 10, Pin 12, Pin 13, Pin 15\.

> **Agregado (2026-10-24):** C2 de 100 nF entre FLEX y PWR_GND, que filtra la lectura del flex. La usuaria lo colocó en la PCB. Ya se verificaron en la placa la conexión de R1 a GND, FLEX hasta la ESP32 y la orientación de J5/J6.

> **SW1 corregido (2026-10-24, captura `Downloads\a.jpeg`):** pin 1 (pad central = común físico) → J5 pin 15 (VIN); pin 3 → J4 pin 1 (batería +); pin 2 sin conectar (apagado). En esta huella, el orden de los pads es 3–1–2.
