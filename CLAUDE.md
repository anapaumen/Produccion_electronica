# Proyecto: Guante Air Mouse + Garra robótica (ESP32)

Este archivo se carga automáticamente cuando Claude Code se abre en esta carpeta.

## Sincronización con GitHub (repo público, se trabaja desde más de una computadora)

Este proyecto vive también en `https://github.com/anapaumen/Produccion_electronica` (repo público). La usuaria lo retoma desde distintas computadoras, cada una con su propia sesión de Claude, así que **esta carpeta puede haber cambiado desde la última vez que la viste**.

0. **Al abrir la carpeta, antes de leer nada ni responder nada del proyecto, revisar cambios en este orden:**
   a. `git status` — si hay cambios locales sin commitear (de una sesión anterior que se cortó), revisarlos con la usuaria antes de seguir; no descartarlos.
   b. `git pull` (o `git fetch` + comparar) — traer lo que haya subido otra computadora. Avisar si hay cambios nuevos y resumir qué trajeron. Si hay conflicto de fusión, no resolverlo por cuenta propia: preguntar a la usuaria qué versión vale.
   c. **Comparar `firmware/<sketch>/<sketch>.ino` contra el original en `Documents\Arduino\<sketch>\<sketch>.ino`** (incluye `mouseconadapparagarra`, `pruebareceptora`, `i2c_scanner_guante`). Si difieren, decir cuál archivo es más reciente (fecha de modificación) y preguntar a la usuaria cuál vale antes de sobrescribir nada — pudo haber editado el `.ino` real en Arduino IDE sin que el repo se enterara.
1. **Nunca dejar cambios solo en local. La usuaria no quiere nada que viva únicamente en esta computadora: todo archivo que se cree o edite en esta carpeta se sube de inmediato**, no se acumula para "el final de la sesión":
   - Después de cada edición o creación de archivo (incluido `ESTADO_ACTUAL.md`, cualquier `docs/CONTEXTO_*.md`, esquemáticos nuevos, etc.), hacer en ese mismo momento `git add` + `git commit` (mensaje corto que resuma el cambio) + `git push`, antes de pasar a la siguiente tarea.
   - Si se editó algún sketch en `Documents\Arduino\...`, copiar esa versión a su `firmware/<sketch>/` correspondiente en esta carpeta y subirla igual, de inmediato — para que el repo y lo que de verdad está en la placa no se desincronicen.
   - Si por lo que sea queda algo sin subir al cerrar la respuesta (p. ej. un `git push` falló), decirlo explícitamente a la usuaria en vez de dejarlo pendiente en silencio.
   - Si `git push` falla por cambios remotos nuevos, hacer `git pull` primero y resolver o avisar, nunca forzar (`--force`). **El local y el repo deben quedar iguales siempre, en todo momento, no solo al cerrar la sesión.**
2. Es un repo **público**: no subir credenciales, tokens, ni nada sensible. El historial de commits y el contenido son visibles para cualquiera.
3. Punto de entrada para una sesión nueva en otra computadora: leer primero `CONTEXTO_RAPIDO.md` (resumen de 1 página con "dónde nos quedamos" y qué leer después).

## Registro de chats y comentarios (OBLIGATORIO para todo Claude, en cualquier computadora)

Cada vez que la usuaria mande algo (comentarios, decisiones, archivos, capturas, correcciones), **ir guardando una copia en markdown** en `docs/chats/`:

1. Un archivo por sesión: `docs/chats/AAAA-MM-DD_sesion_<computadora-o-usuario>.md` (si ya existe el del día en esa computadora, seguir agregando).
2. Contenido: (a) **comentarios de la usuaria** casi textuales, numerados; (b) **acciones de Claude** y su resultado; (c) **estado al cierre** y qué sigue. Anotar también archivos nuevos que entregó la usuaria y dónde quedaron.
3. Actualizarlo **durante** la sesión, no solo al final (así la otra computadora y el otro Claude ven el hilo completo tras el `git pull`). No borrar entradas previas; no subir nada sensible (repo público).
4. Se hace commit + push junto con lo demás al terminar. Este registro complementa, no reemplaza, a `ESTADO_ACTUAL.md`.

## Instrucciones para Claude al iniciar cada sesión

1. **Leer antes de responder cualquier cosa del proyecto:**
   - `CONTEXTO_RAPIDO.md` — punto de entrada rápido (qué es el proyecto, fase actual, dónde nos quedamos).
   - `ESTADO_ACTUAL.md` — en qué fase vamos, qué está probado y qué está pendiente (fuente de verdad del estado e historial completo).
   - `docs/CONTEXTO_ROBOT.md`, `docs/CONTEXTO_GUANTE.md`, `docs/CONTEXTO_FIRMWARE.md`, `docs/CONTEXTO_PENDIENTES.md` — contexto compacto por área, generados 2026-12-01; si la pregunta es específica de una de estas áreas, leer el que corresponda.
   - `esquematico/CONEXIONES_VERSION_FINAL_2026-10-24.md` — **fuente de verdad de todas las conexiones** de la PCB del robot (la usuaria confirmó que coincide con su Altium). El md `descripci_n_del_esquem_tico_electr_nico.md` es la v5 del 2026-10-22 y está **desactualizado** (sin RST/SLP a 3.3V, STEP_U2 en IO14, P3 viejo); consérvalo solo como historial. `docs/revision_pcb/VERIFICACION_ESQUEMATICO_FINAL_3_agentes.md` también trae un snippet de firmware con pines de la garra desactualizados (de antes del cambio IO15/IO4 del 2026-10-24); no usarlo como fuente de pines.
   - Si la pregunta toca diseño o firmware: `docs/Guia_programacion_guante_y_garra_ESP32.md`.
2. **Revisar si cambiaron los sketches** (ver rutas abajo): comparar su fecha de modificación con la última entrada de `ESTADO_ACTUAL.md`. Si cambiaron, leerlos antes de proponer cambios. No asumir valores del código (como flags `true`/`false`) desde la documentación sin confirmarlos contra el archivo `.ino` real: ya pasó que `ESTADO_ACTUAL.md` quedó desactualizado en eso.
3. **Conexiones:** usar únicamente lo que dice `CONEXIONES_VERSION_FINAL_2026-10-24.md` (o la versión final más reciente que entregue la usuaria). La imagen `esquematico_pcb_2026-10-22.jpeg` es solo ilustrativa: **ignorarla para el análisis**; ante cualquier diferencia manda el md. No proponer ni dar por hecha otra asignación de pines a menos que la usuaria pida cambiarla. Si algo del esquemático parece inconsistente o riesgoso, señalarlo y preguntar; no corregirlo por cuenta propia.
4. **Al terminar cada sesión con avances** (pruebas hechas, decisiones, cambios de código o de hardware): actualizar `ESTADO_ACTUAL.md` con fecha absoluta (AAAA-MM-DD), qué se hizo, qué resultado dio y qué sigue. Agregar al historial; no borrar entradas anteriores. Luego seguir la regla de sincronización de arriba (commit + push).
5. **Si la usuaria entrega un esquemático o documento nuevo:** guardarlo en `esquematico/` o `docs/` tal cual, conservar el anterior con su fecha en el nombre y actualizar las referencias de este archivo.
6. **Seguridad con motores:** no indicar que se energice un motor sin antes confirmar alimentación, driver y ajuste de corriente. Las pruebas se hacen de un actuador a la vez, empezando con baja potencia.

## Cómo trabajar con la usuaria

- Responder en español, con pasos claros, concretos y numerados.
- Pruebas pequeñas y verificables antes de integrar. Una cosa a la vez.
- No se puede compilar desde la terminal (no hay `arduino-cli`): la usuaria compila y sube desde Arduino IDE. Decirlo siempre que se entregue código sin compilar.
- Cuando se pide un dato, explicar para qué sirve.

## Contexto general

Guante con ESP32 que funciona como **Air Mouse BLE** para la computadora (uso previsto en SolidWorks) y como **control inalámbrico por ESP-NOW** de un mecanismo robótico. Referencia de movimiento: video `43526.mp4` (giro de base + inclinación de brazo, con garra en el extremo).

**Mecanismo (exactamente tres actuadores):**

| Actuador | Movimiento | Motor | Driver |
| --- | --- | --- | --- |
| Motor Z | Gira la base (eje vertical) | Paso a paso 17HS4401 (NEMA 17, ~1.7 A/fase, ~1.5 Ω) | DRV8825 — U1 / conector P1 |
| Motor Y | Inclina el brazo | Paso a paso 17HS4401 | DRV8825 — U2 / conector P2 |
| Garra | Abre/cierra 3 dedos (subactuada) | Motorreductor JGA25-370 **con encoder** | ROB-14450 (TB6612FNG) — U3 / conector **J2** (antes llamado P3) |

- No hay rotación en X ni traslación vertical.
- Los 17HS4401 no tienen encoder. **Sin finales de carrera:** el cero de cada eje se fija con un comando (Monitor Serie o guante) después de llevar el eje a una marca física; límites por software.
- Encoder del JGA: se cablea en la PCB pero **no se usa en la primera versión** del código. Uso previsto después: detectar que la garra se trabó (motor encendido sin pulsos) y detenerla.
- **ESP32 del robot alimentada por USB desde la computadora** (sin regulador 12→5 V). Apagar siempre los 12 V antes de quitar el USB.
- Las decisiones de diseño vigentes y las conexiones acordadas pendientes de pasar al md están en `ESTADO_ACTUAL.md`. Si contradicen al informe de revisión de agentes, mandan las de `ESTADO_ACTUAL.md` (son posteriores y las tomó la usuaria).

**Placas:** dos ESP32-WROOM-32 (en la PCB: ESP32-DevKitC de 38 pines). Arduino-ESP32 **3.3.12**. Partition Scheme: **Huge APP** (BLE + ESP-NOW no caben en la partición por defecto).

**Lección aprendida:** el Pololu DRV8825 tiene **pull-down** interno en SLEEP (1 MΩ) y RESET (100 kΩ); deben ir a alto. No confundir con el A4988 (que sí trae pull-up en SLEEP). Verificar siempre contra el datasheet antes de afirmar comportamiento de un módulo.

**Archivos de código:** copia de trabajo en `firmware/` dentro de esta misma carpeta (se sube al repo); la usuaria compila y sube desde Arduino IDE abriendo el `.ino` desde `C:\Users\Ana Paula\Documents\Arduino\...` como siempre — **si edita el código, hacerlo en ambos lados** (o copiar el de Arduino a `firmware/` al terminar la sesión) para que no se desincronicen.

| Placa | Sketch | Notas |
| --- | --- | --- |
| Guante (emisor) | `firmware/mouseconadapparagarra/mouseconadapparagarra.ino` (original en `Documents\Arduino\mouseconadapparagarra\`) | Evolución de `firmware/air_mouse_original_no_se_usa/air_mouse.ino` (versión original, ya no se usa) |
| Robot (receptor) | `firmware/pruebareceptora/pruebareceptora.ino` (original en `Documents\Arduino\pruebareceptora\`) | Por ahora solo recibe y muestra mensajes |
| Diagnóstico | `firmware/i2c_scanner_guante/i2c_scanner_guante.ino` (original en `Documents\Arduino\i2c_scanner_guante\`) | Escáner I2C creado 2026-11-20 para diagnosticar el MPU6050 |

`pruebamotores4dedic`, `pruebaoficialmotores` y `pruebamotoreserwin` **no son de este proyecto** (no están en `firmware/`).

**Bibliotecas (no están en el repo, instalar aparte en la otra computadora):** `Adafruit_MPU6050` (Library Manager de Arduino IDE), `ESP32_BLE_Mouse` (T-vK, https://github.com/T-vK/ESP32-BLE-Mouse — copia local en `Documents\Arduino\libraries\ESP32_BLE_Mouse`, instalar ahí en la otra computadora).

**ESP-NOW:** MAC de la receptora `E0:8C:FE:61:41:40`, canal 1, unicast, sin cifrado. Monitor serie a 115200 baud.

## Estructura de esta carpeta

```
CLAUDE.md                 ← este archivo (instrucciones + contexto estable)
CONTEXTO_RAPIDO.md        ← punto de entrada para una sesión nueva en otra computadora (2026-12-01)
ESTADO_ACTUAL.md          ← fase actual, pendientes e historial (se actualiza cada sesión)
kicad_guante/                                  ← proyecto KiCad de la PCB del guante (Guante.kicad_pro; production/ = Gerbers/BOM/CPL; cargado 2026-12-01 sin .history)
altium_robot/                                  ← proyecto Altium de la PCB del robot (Motores.PrjPcb, Sheet1.SchDoc, PCB1.PcbDoc, Project Outputs/ = Gerbers/BOM/DRC; cargado 2026-12-01 sin History/ ni __Previews/). SchDoc/PcbDoc son binarios de Altium: no se pueden leer como texto, solo con Altium instalado; el BOM, pick&place y DRC sí son texto legible. Ver `docs/CONTEXTO_ROBOT.md`.
  LEEME_KICAD.md                                 ← requisitos: KiCad 10.0 + librería PCM_fab; cerrar KiCad antes de git; no editar el mismo archivo en 2 PCs a la vez
firmware/                 ← copia de los sketches reales (2026-12-01); originales en Documents\Arduino\...
  mouseconadapparagarra/mouseconadapparagarra.ino   ← guante (emisor)
  pruebareceptora/pruebareceptora.ino               ← robot (receptor)
  i2c_scanner_guante/i2c_scanner_guante.ino         ← diagnóstico I2C (creado 2026-11-20)
  air_mouse_original_no_se_usa/air_mouse.ino        ← versión original, ya no se usa, solo historial
esquematico/
  descripci_n_del_esquem_tico_electr_nico.md   ← conexiones oficiales de la PCB del robot
  esquematico_pcb_2026-10-22.jpeg              ← imagen del esquemático
  CONEXIONES_VERSION_FINAL_2026-10-24.md       ← FUENTE DE VERDAD (incluye cambios del layout: P1/P2 pines 3-4, IO15/IO4)
  CONEXIONES_VERSION_FINAL_2026-10-23.md       ← versión anterior (historial)
  GUANTE_conexiones_2026-10-24.md              ← PCB del guante (KiCad). El cuerpo del md tiene errores: mandan las notas y el esquemático de KiCad (capturas de la usuaria)
docs/
  chats/                                       ← registro por sesión de comentarios de la usuaria y chats (ver regla arriba)
  CONTEXTO_ROBOT.md                            ← contexto compacto: hardware del robot (2026-12-01)
  CONTEXTO_GUANTE.md                           ← contexto compacto: hardware del guante (2026-12-01)
  CONTEXTO_FIRMWARE.md                         ← contexto compacto: firmware de ambas placas (2026-12-01)
  CONTEXTO_PENDIENTES.md                       ← checklist único y vigente de pendientes (2026-12-01)
  Guia_programacion_guante_y_garra_ESP32.md    ← especificación y orden de fases
  Resumen_conversacion_guante_y_motores.md     ← resumen de una conversación previa
  Recomendaciones_practicas_placa_robot.md     ← qué hacer antes/durante las pruebas con la placa armada (retomar al probar motores)
  CHECKLIST_LAYOUT_PCB.md                      ← orden de ruteo y anchos de pista para el layout en Altium
  REGLAS_DISENO_JLC_ALTIUM.md                  ← reglas de diseño (mínimos JLC + valores elegidos) y dónde ponerlas en Altium
  DIAGRAMA_ACOMODO_PCB.jpg                     ← diagrama de acomodo recomendado de componentes (vista superior)
  diagrama_acomodo_pcb.py                      ← script (matplotlib) que genera el diagrama, por si hay que regenerarlo
  REVISION_PCB_GUANTE_5_agentes_2026-10-24.md  ← revisión de la PCB del guante (5 agentes) y seguimiento
  NOTAS_FIRMWARE_GUANTE.md                     ← pines del guante según la PCB y notas para su firmware
  revision_pcb/                                ← revisión de la PCB del robot por 3 equipos de agentes (2026-10-22)
    VERIFICACION_ESQUEMATICO_FINAL_3_agentes.md ← verificación del esquemático final + pines/constantes del firmware (leer este primero)
    REDISENO_MINIMO_auditoria_5_agentes.md     ← auditoría del rediseño mínimo (BOM JLC, layout, serigrafía)
    INFORME_FINAL_revision_pcb.md              ← revisión "blindada" inicial (parcialmente superada)
    A1/A2 (diseños desde cero), B1/B2 (comparaciones), V (veredicto A+B), C1/C2 (revisión final)
```
