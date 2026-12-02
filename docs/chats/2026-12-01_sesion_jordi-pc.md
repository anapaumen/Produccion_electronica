# Chat 2026-12-01 — computadora de Alessandro/Ana (usuario del sistema "jordi")

Registro de lo que la usuaria dijo y de lo que se hizo. Mantener en este formato: comentarios de la usuaria (citados o resumidos fielmente) + acciones de Claude + resultado.

## Comentarios de la usuaria
1. Preguntó si Claude tenía acceso al repo `anapaumen/Produccion_electronica`. (Sí, público, leído con `gh`.)
2. "Vuelve a revisar el repo y clónalo en mi escritorio; trabajaré con otra persona con otro Claude en otra computadora, nosotros trabajaremos desde aquí; revisa todo y dime qué instrucciones hay para ti."
3. "El KiCad está en mis descargas, es un zip (`Guante.zip`); trabajaremos con él. Cárgalo al repo, descomprímelo, y cuando lo tengas abre mi KiCad. Recuerda: cada vez que yo te mande algo, todos mis comentarios y nuestros chats ve haciendo una copia en mds; déjalo en las instrucciones, tanto para mí como para el otro usuario (instrucciones generales para ambos Claude). Cuando acabes, abre en KiCad el guante."

## Acciones de Claude
- Clonó el repo en `OneDrive\Escritorio\Produccion_electronica` y leyó `CLAUDE.md`, `CONTEXTO_RAPIDO.md`, `CONTEXTO_PENDIENTES.md` y `ESTADO_ACTUAL.md`.
- Descomprimió `Downloads\Guante.zip` en `kicad_guante/` (proyecto KiCad: `Guante.kicad_pro/.kicad_sch/.kicad_pcb`, `production/` con Gerbers, BOM, CPL, `bom/ibom.html`). **No se incluyó** la carpeta `.history/` (repo git anidado de KiCad, ~2 MB, historial de guardados) ni `_restore_backup_*`; siguen en el zip original de la usuaria.
- Agregó a `CLAUDE.md` la regla de registrar chats en `docs/chats/` (para ambos Claude).
- Abrió `kicad_guante/Guante.kicad_pro` en KiCad.

## Estado al cierre
- KiCad del guante versionado en el repo, listo para trabajar. Sin cambios de diseño todavía.

## Continuación (misma sesión)
4. Usuaria: "se supone que ya estoy como colaborador, revisa otra vez" → era colaboradora; el 403 se resolvió, push OK tras hacer pull (el otro Claude había subido cambios a `CLAUDE.md`).
5. Usuaria: "vale, revisa y arregla problemas de versiones, dale" → Claude revisó y corrigió:
   - KiCad del proyecto es **versión 10.0** (instalado aquí: 10.0). Documentado en `kicad_guante/LEEME_KICAD.md`, junto con la librería de terceros `PCM_fab` que hay que instalar por PCM.
   - `fp-lib-table`/`sym-lib-table` apuntaban a `C:/Users/jorge/...KiCad_Esp32.pretty` (inexistente y sin uso en el diseño): se vaciaron.
   - Se dejaron de versionar `*.lck` y `*.kicad_prl` (`.gitignore`) y se fijó LF para archivos KiCad (`.gitattributes`).
   - Regla: cerrar KiCad antes de pull/push; no editar el mismo `.kicad_pcb/.kicad_sch` a la vez en dos PCs (no se pueden fusionar).

## Revisión del KiCad del guante y plan de mediciones
6. Usuaria: "haremos pruebas de todo, tengo un multímetro Hioki; lo que me falta soldar es la resistencia (R1, flex) y un capacitor (C2); revisa el KiCad esquemático y PCB y dime si entiendes todo; quiero descubrir por qué se quemó el MPU anterior; ya conecté uno nuevo; lo único que no está puesto es R1, C2 y la pantalla; hagamos mediciones."
7. Claude revisó (netlist exportada con kicad-cli 10.0.5, render del PCB): el diseño coincide con la documentación.
   - J5 (izq. DevKit): 4=IO34 FLEX, 6=IO32 BTN_IZQ, 7=IO33 BTN_D, 8=IO25 BTN_RUEDA, 9=IO26 SW5, 14=GND, 15=VIN. J6 (der.): 1=3V3, 2=GND, 6=IO16 DC, 7=IO17 RES, 8=IO5 SDA(MOSI), 9=IO18 SCK, 11=IO21 SDA_MPU, 14=IO22 SCL_MPU.
   - J1 pantalla: 1 GND, 2 VCC(3.3V), 3 SCK, 4 SDA, 5 RES, 6 DC, 7 BLK(3.3V). J3 flex: 1=3.3V, 2=FLEX. R1 47k entre FLEX y GND; C2 100nF entre FLEX y GND. C1 470µF entre 3.3V y GND. SW1: pin1 (común)→VIN, pin3→J4.1.
   - **J2 (MPU, 8 pines, vertical, rotado 180°):** pin 8 = +3.3V (VCC), 7 = GND, 6 = SCL, 5 = SDA, pines 1-4 sin conexión (XDA, XCL, AD0, INT del GY-521). En el PCB el pin 8 queda ARRIBA (y=146.84 mm) y el pin 1 abajo (y=164.62 mm) al verlo con los dedos hacia arriba. El módulo GY-521 (VCC,GND,SCL,SDA,XDA,XCL,AD0,INT) debe entrar con VCC en el pin 8. **La serigrafía NO tiene texto de orientación (solo designadores)**: hipótesis de causa del MPU quemado = módulo insertado al revés (3.3V caería en INT y GND en AD0, con el chip sin alimentar por VCC). A confirmar con mediciones y con la usuaria.
   - Sin hallazgos de error en el esquemático. Mejora posible (no urgente): agregar texto de serigrafía "MPU VCC↑" junto a J2 en una futura revisión.

## Mediciones parte A (sin alimentación, multímetro Hioki, MPU nuevo puesto, R1/C2/pantalla sin poner)
8. Usuaria reportó: (1) 3V3-GND empieza en ~400 kΩ y sube sin detenerse, marca MΩ, luego vuelve a bajar a kΩ y se repite (inestable). (2) SDA(D21)-GND = 0.6-0.7 Ω, igual con puntas invertidas. (3) SCL(D22)-GND = 0.6 Ω en ambos sentidos. (4) 3V3-D21 = 31.82 kΩ; 3V3-D22 = 1.97 kΩ. (5) Orientación del módulo MPU correcta, y la del anterior también estaba bien.
9. Claude: se descarta la hipótesis de módulo insertado al revés. SDA y SCL a ~0.6 Ω de GND es prácticamente un corto en ambas líneas (coherente con el síntoma previo "SCL atorado en 0V"); no cuadra con 3V3-D21 = 31.8 kΩ si fuera corto franco → falta medir la resistencia de las puntas (cero) y aislar: quitar el MPU de J2 y repetir SDA/SCL-GND; medir el módulo suelto. Sospechas: módulo nuevo dañado/corto interno, puente de soldadura en J2 (pines 5/6/7 adyacentes SDA/SCL/GND) o en el módulo, o corto en la placa.

## Aclaración de la usuaria y paso a parte B
10. Usuaria: puntas juntas = 0.4 Ω; los "0.6 Ω" eran continuidad entre el pin SDA/SCL de la ESP32 y su pin correspondiente (no un corto a GND); entre SDA y SCL ~4.x kΩ.
11. Claude corrigió su lectura: las pistas SDA/SCL tienen ~0.2 Ω → continuidad buena, NO hay corto. Medir resistencia a través de chips sin alimentar no es concluyente (pull-ups + diodos internos + C1/regulador). Se pasa a parte B (con USB): 3V3, VCC del módulo, SDA/SCL en reposo (~3.3 V), VIN (~4.5-5 V), temperatura del chip, escáner I2C (0x68).

## Prueba del Air Mouse con el sketch del repo
12. Usuaria: "voy a conectarlo y revisa si funciona; probemos el código del repo a ver si hacemos funcionar el mouse aéreo; dime de qué estar pendiente para evitar que se queme."
13. Claude leyó `firmware/mouseconadapparagarra/mouseconadapparagarra.ino`: usa I2C por defecto (21/22), botones 32/33/25 con INPUT_PULLUP, ENVIAR_CLICS=true, calibra 3 s + 2 s al arrancar, ESP-NOW a la receptora (fallos de envío son inofensivos si no hay receptora), BLE mouse. No usa flex, pantalla ni SW5. No se pudo compilar desde la terminal (sin arduino-cli). Se entregó lista de precauciones (no conectar/desconectar nada con USB puesto, vigilar temperatura/3V3, no doblar la placa encendida, etc.).

## Carga del sketch y diagnóstico del I2C (Claude subió el código desde esta PC)
14. Usuaria: "ya conecté, cárgalo tú, la ESP ya está conectada a mi compu."
15. Claude: `arduino-cli` 1.5.1 disponible; core esp32 3.3.2 (no 3.3.12), librerías en `OneDrive\Documentos\Arduino\libraries`. Faltaba `ESP32_BLE_Mouse`: se clonó T-vK y se parcheó (ver `firmware/NOTA_BLE_MOUSE_PARCHE.md`). Compiló (52 %) y se subió a COM3 (CP210x).
16. Salida serie del sketch del guante: arranca bien (ESP-NOW listo, BLE listo, botones HIGH en reposo, envíos ESP-NOW fallan por no haber receptora → normal), PERO `mpu.begin()` falla con `i2c.master: probe device timeout` repetido → bus I2C colgado.
17. Diagnóstico `firmware/diagnostico_lineas_i2c`: con el MPU nuevo puesto y USB conectado, **SDA (IO21) y SCL (IO22) leen LOW siempre, incluso con INPUT_PULLUP** (con pull-up interno ~45 kΩ debería leer HIGH). Las dos líneas están a nivel bajo → corto a GND o módulo reteniéndolas. Mismo síntoma que el MPU anterior. Siguiente: USB fuera, quitar el módulo MPU, repetir (si suben a HIGH el problema es el módulo/sus soldaduras; si siguen LOW, es la placa/ESP32). Medir SDA/SCL-GND sin alimentación con el módulo fuera.

18. Usuaria: "¿tengo que desoldar el MPU? está soldado y es medio friega desoldarlo." → el módulo está soldado directo (no en socket). Claude propone aislar SIN desoldar: medir SDA/SCL/VCC contra GND sin alimentación en los pines del módulo y con alimentación (voltajes), inspección visual de soldaduras; desoldar solo si es imprescindible.

19. Mediciones sin alimentación (MPU soldado, no se desoldó): D21-GND ≈ 14-15 MΩ (a veces 1.8 MΩ, nunca menos de 1 MΩ); D22-GND ≈ 22 MΩ; SDA-GND, SCL-GND y VCC-GND (módulo) todos en MΩ y VCC-GND sube con el tiempo (carga de capacitor); VCC-SDA empieza en kΩ "negativos" y sube a kΩ positivos (capacitor descargándose).
20. Claude: NO hay corto físico a GND (todo en MΩ) y VCC del módulo sí está conectado al riel 3V3 (carga C1). Las líneas SDA/SCL solo bajan CON alimentación → hipótesis: el riel interno del GY-521 (después de su regulador) está colapsado/el chip retiene las líneas, o VCC no llega con 3.3 V. Siguiente: medir con USB: V en VCC del módulo, SDA y SCL; continuidad 3V3(ESP)→VCC módulo; temperatura del chip. Máx. ~1 min encendido.

21. Usuaria: "no tengo continuidad en varios pines del MPU; al volver a soldar creo que me llevé el anillito de cobre que daba continuidad, ¿qué procede?"
22. Claude: NO energizar hasta tener continuidad en los 4 pines usados (VCC→3V3, GND→GND, SCL→D22, SDA→D21: 0.4-0.8 Ω). Hipótesis fuerte de la causa de los MPU "quemados"/líneas bajas: **GND del módulo flotando o intermitente con VCC/SDA/SCL conectados** (corriente por los diodos ESD del chip). Reparación según el caso: (a) barril metalizado intacto → resoldar con flux; (b) pad levantado → puente de alambre fino desde el pin del módulo al pin equivalente de la ESP32 (o a un punto de la misma red), sin recalentar el flex; (c) pad del módulo dañado → cambiar el módulo y soldar con flux/330 °C/pocos segundos. Pendiente: saber qué pines fallan y de qué lado se levantó el cobre.

23. Usuaria: "voy a desoldar y usar una placa nueva, desoldaré todo; dime a qué temperatura la pistola de calor es de boquilla grande."
24. Claude: recomendó 320-350 °C (estaño con plomo ~300-330; sin plomo máx. ~350-370), flujo de aire bajo, flux, boquilla en movimiento, máx. 20-30 s por zona, retirar ESP32/MPU/pantalla antes, proteger vecinos con Kapton, y malla/bomba para limpiar barriles; el flex (poliimida + refuerzo FR4 0.2 mm) no tolera calor prolongado. En la placa nueva: verificar continuidad de los 4 pines del MPU y soldar GND primero antes de energizar.

## Cierre de sesión (PC de la usuaria)
25. Usuaria: "listo, ya soldamos todo nuevo en una placa nueva y en continuidades todo en orden; seguiremos en la otra computadora, guarda cambios todo por ahorita aquí."
26. Claude: actualizó `ESTADO_ACTUAL.md` (Historial 2026-12-01), `CONTEXTO_RAPIDO.md` y `docs/CONTEXTO_PENDIENTES.md`, y subió todo. **Estado:** placa nueva soldada, continuidad OK, sin energizar; ESP32 con `diagnostico_lineas_i2c` cargado. **Sigue:** voltajes con USB → escáner I2C → sketch del mouse → soldar R1/C2/pantalla.

## 2026-12-02 — sincronización final (PC "jordi")
27. Usuaria: "ahí quedamos por hoy, actualiza en donde se haya quedado el repo, actualiza el repo."
28. Claude: `git pull` trajo 9 commits de la otra computadora (MPU en 0x68 en la placa nueva, Air Mouse completo funcionando, proyecto Altium en `altium_robot/`, motores Z e Y probados). Se actualizaron los resúmenes de fase en `CONTEXTO_RAPIDO.md` y `ESTADO_ACTUAL.md` y se subió. **Sigue:** garra (J2) y firmware de jog/cero/límites (robot); R1, C2, pantalla y flex (guante); paquete binario ESP-NOW; comprar MT3608 y C2.
