# Proyecto KiCad del guante — requisitos para abrirlo en cualquier computadora

- **Versión de KiCad: 10.0** (los archivos están guardados con `generator_version 10.0`). Con KiCad 9 o anterior no abre bien; usar la misma versión en ambas computadoras.
- **Librería de terceros `PCM_fab` (Fab Academy)**: se instala desde KiCad → *Plugin and Content Manager* → buscar "fab". La usan `R_1206`, `PWR_FLAG` y `PWR_GND`. Sin ella salen símbolos/huellas faltantes.
- Las demás librerías son las estándar de KiCad (Device, Connector_Generic, Switch, power, Capacitor_SMD, Button_Switch_THT, Connector_PinSocket).
- `fp-lib-table` y `sym-lib-table` del proyecto están vacíos a propósito: antes apuntaban a `C:/Users/jorge/...\KiCad_Esp32.pretty`, una ruta que no existe y que el diseño no usa (2026-12-01).
- No subir `*.lck` ni `*.kicad_prl` (los ignora `.gitignore`). **Cerrar KiCad antes de hacer `git pull` / `commit` / `push`** y no abrir el mismo proyecto a la vez en dos computadoras: los `.kicad_pcb`/`.kicad_sch` no se pueden fusionar a mano; el último que suba pisa al otro, así que avisarse antes de editar.
