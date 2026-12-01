# Guía para generar los programas del guante y la garra robótica

**Proyecto:** sistema teleoperado dual con Air Mouse BLE y garra subactuada de tres dedos.  
**Actualización:** 16 de octubre de 2026.  
**Propósito:** dejar una especificación que permita desarrollar, revisar y cargar los programas de las dos ESP32 en Arduino IDE.

Este documento recoge el planteamiento acordado en esta conversación y propone un orden de implementación. **No es todavía un firmware listo para cargar:** faltan modelos de motores y drivers, conexiones y parámetros mecánicos. Las decisiones propuestas se identifican expresamente para distinguirlas de los requisitos confirmados.

## 1. Qué vamos a construir

El proyecto tiene un guante que envía órdenes inalámbricas a un mecanismo robótico. Su referencia de movimiento es el video adjunto `43526.mp4`: se conserva el giro de la base y la inclinación del brazo, y en el extremo se coloca la garra de tres dedos.

El mecanismo tendrá exactamente estos actuadores:

| Actuador | Movimiento | Tipo de motor |
| --- | --- | --- |
| Motor Z | Gira la base alrededor del eje vertical Z | Paso a paso |
| Motor Y | Inclina el brazo alrededor del eje Y | Paso a paso |
| Motor de la garra | Abre o cierra los tres dedos mediante el mecanismo subactuado | Motorreductor DC |

**Total: dos motores paso a paso y un motorreductor DC.** No se incorpora la rotación de las pinzas alrededor de X que aparece en la referencia. Abrir o cerrar los dedos es una función independiente de los dos ejes del brazo.

El eje Y corresponde a una **rotación**: el extremo describe un arco al inclinarse el brazo. Este planteamiento no requiere medir la altura absoluta de la mano ni calcular un desplazamiento vertical rectilíneo.

## 2. Distribución entre las dos ESP32

| Elemento | ESP32 del guante: emisor | ESP32 del mecanismo: receptor |
| --- | --- | --- |
| Entrada principal | IMU de la familia MPU y botones | Paquetes recibidos por ESP-NOW |
| Procesamiento | Calibración, filtrado y conversión de gestos a órdenes | Validación de órdenes y control de los motores |
| Comunicación | BLE con la computadora y ESP-NOW con el receptor | ESP-NOW con el guante |
| Salidas | Movimiento y clics del mouse; órdenes para el robot | Señales a dos drivers de pasos y a un puente H |
| Ubicación | Guante, con la PCB flexible prevista | Mecanismo robótico |
| Pantalla TFT | Prevista; su controlador y conexión deben confirmarse | No requerida para la primera integración |

La función de las dos placas es permitir que el guante y el mecanismo estén separados sin un cable de control entre ellos. Los motores se conectan **por cables a sus drivers**, y los drivers a la ESP32 receptora. ESP-NOW transmite datos, no energía. La comunicación no requiere un router [1].

La alimentación de los motores debe dimensionarse por separado de la lógica. Las conexiones de tierra se resuelven dentro de cada conjunto según el driver y su aislamiento; **no se necesita tender un cable GND entre guante y robot para usar ESP-NOW**.

## 3. Qué está confirmado y qué falta decidir

### 3.1 Requisitos confirmados

- Dos ESP32 comunicadas mediante ESP-NOW.
- Guante con sensor MPU para detectar movimiento.
- Air Mouse BLE para la computadora, con uso previsto en SolidWorks.
- Conservar las funciones de clic izquierdo, derecho y central contempladas en el Air Mouse.
- Dos ejes mecánicos: rotación Z de la base e inclinación Y del brazo.
- Dos motores paso a paso para esos ejes.
- Garra subactuada de tres dedos accionada por un motorreductor DC.
- Desarrollo en Arduino IDE mediante archivos `.ino`.
- PCB flexible para el conjunto del guante.

El clic central significa **presionar el botón de la rueda**, no generar desplazamiento de rueda. Las acciones que SolidWorks asigne a ese clic dependen de la aplicación; el guante emite eventos de mouse.

### 3.2 Decisiones pendientes

| Dato por definir | Por qué hace falta |
| --- | --- |
| Modelo exacto y pinout de las dos placas ESP32 | WROOM-32 identifica el módulo, pero no todas las conexiones de una placa de desarrollo |
| Modelo del MPU y cómo estará orientado sobre el guante | Determina biblioteca, dirección y relación entre ejes del sensor y movimientos |
| Modelos de los dos motores paso a paso | Determinan corriente, pasos por vuelta y prestaciones |
| Modelo de cada driver | Determina si se usa STEP/DIR o secuencias de bobinas |
| Modelo del motorreductor DC | Determina tensión, corriente, velocidad y necesidades del puente H |
| Puente H elegido | Determina pines y tabla de avance, retroceso, frenado y reposo |
| Reducción mecánica de cada eje | Relaciona pasos del motor con grados del brazo |
| Límites físicos de Z e Y | Evita golpear topes o enrollar cables |
| Referencia de posición de cada eje | Permite conocer dónde empieza el movimiento |
| Finales de carrera, encoder o procedimiento manual de referencia | Define cómo hacer homing y comprobar límites |
| Botones o sensores para abrir/cerrar la garra | El control de los dedos del guante no está definido |
| Forma de detener la garra al llegar al tope o sujetar un objeto | Hace falta para evitar mantener el motor bloqueado |
| Selector de modo y habilitación del robot | Define cuándo los gestos controlan mouse o mecanismo |
| Modelo/controlador de la TFT | Hace falta para programar su interfaz |
| Sketch actual del Air Mouse y sus bibliotecas | Permite integrar lo que ya funciona sin reconstruirlo de memoria |
| Versión del paquete Arduino-ESP32 y de las bibliotecas | Evita mezclar APIs incompatibles |
| Alimentaciones y regulación de ambos conjuntos | Permite verificar niveles y comportamiento al arrancar |

**No asignar como definitivos pines, velocidades, corrientes, relaciones de transmisión ni tiempos de recorrido que no se hayan confirmado.** Se puede desarrollar la estructura y la comunicación con las salidas de motor deshabilitadas mientras se reúnen estos datos.

## 4. Comportamiento de control propuesto

Esta sección es una propuesta para la primera implementación, no una decisión adicional ya tomada por la usuaria.

### 4.1 Dos modos de uso

| Modo | Acción del guante | Acción del robot |
| --- | --- | --- |
| MOUSE | Envía movimiento y clics por BLE | Permanece desarmado |
| ROBOT | Envía órdenes para Z, Y y garra por ESP-NOW | Ejecuta órdenes válidas cuando está habilitado |

La selección física de modo queda pendiente. Al pasar a MOUSE, el guante debe enviar una orden neutral y desarmada al receptor, y liberar cualquier botón BLE que estuviera presionado al cambiar de modo.

La propuesta inicial separa las acciones de usuario por modo. BLE y ESP-NOW pueden mantenerse inicializados si la integración lo requiere. Si después se quiere controlar ambos destinos simultáneamente, habrá que definir esa conducta y medir su funcionamiento: ambas comunicaciones comparten recursos de radio en la ESP32 [3].

### 4.2 Relación entre gesto y movimiento

Propuesta inicial: convertir la **velocidad de giro de la mano** en una orden de velocidad para cada articulación.

| Entrada del guante | Orden al robot |
| --- | --- |
| Giro horizontal de la mano | Girar la base alrededor de Z |
| Giro vertical de la mano | Inclinar el brazo alrededor de Y |
| Mano quieta, después de compensar ruido | Orden de velocidad cero para ambos ejes |
| Control de apertura activo | Abrir la garra |
| Control de cierre activo | Cerrar la garra |
| Ningún control de garra activo | Detener el motor DC |

Esta propuesta no garantiza que el ángulo de la articulación sea idéntico al de la mano. La ganancia relaciona ambas velocidades.

**Si se necesita que el brazo copie un ángulo de la mano**, sustituir esta estrategia por control de posición y definir antes la referencia, el rango y la gestión de deriva. Esa decisión cambia el significado de los datos y debe reflejarse en una nueva versión del protocolo.

Los ejes del MPU dependen de cómo se monta el sensor. Un eje llamado X en el MPU puede ser la entrada adecuada para mover el eje mecánico Y. Deben existir parámetros independientes para seleccionar e invertir cada entrada; no se debe eliminar una lectura del sensor solo porque no exista una articulación mecánica X.

Si el sensor resulta ser un MPU6050, su documentación describe acelerómetro y giroscopio [8]. Una consecuencia para este diseño es que integrar la velocidad de giro para obtener orientación acumula los errores de medida; no se debe prometer un rumbo absoluto estable ni altura absoluta únicamente con esa integración.

### 4.3 Apertura y cierre de la garra

Para las primeras pruebas se propone control mantenido:

- La orden de abrir mueve el motor en un sentido.
- La orden de cerrar lo mueve en el sentido contrario.
- Al soltar el control, el motor se detiene.
- Si abrir y cerrar se activan juntos, el resultado es detener.
- Antes de invertir el sentido, se aplica la secuencia de parada indicada para el puente H.
- Un límite de tiempo independiente detiene cualquier movimiento continuo de la garra.

El límite de tiempo se debe medir y configurar. **Un pulso fijo no demuestra que la garra ya abrió o cerró por completo.** Tampoco indica cuánta fuerza está aplicando.

Para el uso con objetos se debe elegir cómo detectar o limitar el esfuerzo: por ejemplo, medición de corriente, sensor de fuerza, finales de recorrido o una protección mecánica adecuada. Los finales de recorrido por sí solos no detectan necesariamente el contacto con un objeto. No atribuir control de fuerza o posición a un motor DC sin la realimentación correspondiente.

## 5. Información necesaria antes de escribir el firmware final

Completar esta ficha. Se permiten valores pendientes en una versión de diagnóstico con motores deshabilitados.

| Campo | Valor |
| --- | --- |
| Placa ESP32 del guante | POR CONFIRMAR |
| Placa ESP32 del robot | POR CONFIRMAR |
| Versión Arduino-ESP32 | POR CONFIRMAR |
| Bibliotecas del Air Mouse y versiones | POR CONFIRMAR |
| Modelo MPU y biblioteca | POR CONFIRMAR |
| Pines SDA/SCL y orientación del MPU | POR CONFIRMAR |
| Modelo de motor Z y corriente nominal | POR CONFIRMAR |
| Modelo de motor Y y corriente nominal | POR CONFIRMAR |
| Driver Z / interfaz / microstepping | POR CONFIRMAR |
| Driver Y / interfaz / microstepping | POR CONFIRMAR |
| Pasos completos por vuelta de cada motor | POR CONFIRMAR |
| Relación de reducción Z / Y | POR CONFIRMAR |
| Rango permitido Z / Y en grados | POR CONFIRMAR |
| Referencia y sensores de límite Z / Y | POR CONFIRMAR |
| Motorreductor DC / tensión / corriente de bloqueo | POR CONFIRMAR |
| Puente H / pines / niveles lógicos / modo de parada | POR CONFIRMAR |
| Protección de recorrido y esfuerzo de la garra | POR CONFIRMAR |
| Entrada abrir / cerrar | POR CONFIRMAR |
| Entrada selector MOUSE/ROBOT | POR CONFIRMAR |
| Entrada habilitación y procedimiento de rearme | POR CONFIRMAR |
| TFT / controlador / bus / pines | POR CONFIRMAR |
| Alimentación del guante y regulación | POR CONFIRMAR |
| Alimentación del robot y de los motores | POR CONFIRMAR |
| MAC STA del guante / MAC STA del receptor | LEER DE CADA PLACA |
| Canal Wi-Fi común permitido | POR CONFIGURAR |

### Criterios para asignar pines

Consultar la placa exacta y el datasheet [7]. En el ESP32 clásico:

- Evitar los GPIO usados por la memoria flash del módulo.
- Los GPIO 34–39 son de entrada; no sirven para STEP, DIR ni PWM.
- Revisar los pines de arranque antes de conectar periféricos.
- Reservar UART si se utilizará el monitor serial.
- Comprobar conflictos entre MPU, botones, TFT y salidas.
- Verificar que los niveles de entrada y salida sean compatibles con 3.3 V.

Si se incorporan sensores analógicos, preferir ADC1 en el ESP32 clásico cuando Wi-Fi está activo; ADC2 tiene restricciones de uso con Wi-Fi [9]. Los pull-up internos tampoco están disponibles en todos los GPIO: comprobarlo antes de seleccionar entradas para botones.

La LiPo de 3.7 V prevista para el guante requiere una cadena de alimentación verificada para la placa real. No dar por hecho que puede conectarse indistintamente a un pin 3V3, VIN o 5V.

## 6. Archivos de programación que se deberán generar

Cada ESP32 ejecuta un programa distinto. La entrega puede ser una carpeta o ZIP que contenga ambos proyectos.

| Archivo | Función |
| --- | --- |
| `Guante_Emisor/Guante_Emisor.ino` | Lee entradas, procesa el MPU, controla el mouse BLE y envía las órdenes |
| `Guante_Emisor/ConfigGuante.h` | Pines, selección de ejes, ganancias, botones y parámetros del guante |
| `Guante_Emisor/Protocolo.h` | Definición y codificación de los paquetes |
| `Robot_Receptor/Robot_Receptor.ino` | Recibe órdenes, supervisa estados y controla los tres motores |
| `Robot_Receptor/ConfigRobot.h` | Pines, drivers, límites, velocidades y parámetros mecánicos |
| `Robot_Receptor/Protocolo.h` | Copia idéntica del protocolo del emisor |
| `README.md` | Instalación, versiones, conexiones, carga y pruebas |

La carpeta principal de cada sketch debe coincidir con el nombre de su archivo `.ino`. Ambas copias de `Protocolo.h` deben generarse desde una misma definición y verificarse como idénticas.

Mantener funciones separadas para lectura, comunicación y movimiento dentro de cada sketch. Dividir en más archivos solo si ayuda a entender o mantener el código.

## 7. Desarrollo del programa del guante

Implementar en este orden:

1. Inicializar monitor serial y entradas.
2. Detectar el MPU y comprobar lecturas.
3. Calibrar el sesgo del giroscopio con la mano inmóvil.
4. Aplicar conversión de unidades, filtrado y zona muerta.
5. Mostrar por serial qué gesto corresponde a Z y cuál a Y.
6. Leer los controles de apertura, cierre y habilitación.
7. Formar y enviar paquetes ESP-NOW.
8. Integrar el Air Mouse previamente probado.
9. Añadir cambio de modo y liberación de botones BLE.
10. Integrar la pantalla TFT al final.

### Reglas para la lectura del MPU

- Registrar si la biblioteca devuelve grados/s, radianes/s o valores crudos y convertir una sola vez.
- Estimar el sesgo con muestras inmóviles; rechazar o repetir una calibración si hay movimiento.
- Ejecutar la calibración inicial una sola vez por arranque.
- Imprimir “calibración terminada” una sola vez al salir de ese estado.
- Permitir recalibración deliberada con el robot desarmado.
- Aplicar zona muerta basada en el ruido observado; no ocultar una mala calibración aumentando la zona sin comprobarla.
- Mantener ganancias independientes para Z, Y y el mouse.
- Reiniciar filtros/acumuladores cuando se recalibre o cambie el modo.
- Marcar datos inválidos si el sensor falla o deja de actualizarse.

**Zona muerta**, **ganancia** y **rango de medida del sensor** cumplen funciones diferentes: la primera descarta ruido pequeño, la segunda cambia cuánto responde el sistema y el tercero determina el intervalo de velocidades que el MPU puede medir.

### Reglas para el mouse BLE

Usar el sketch real del Air Mouse como punto de partida cuando esté disponible. No reconstruir pines o mapeos anteriores de memoria.

Los botones deben mantener estados de presionado/liberado, con antirrebote. El clic central debe poder mantenerse presionado para las acciones de arrastre de la aplicación; no debe limitarse obligatoriamente a un clic instantáneo. La biblioteca BLE que se elija debe verificarse con la versión instalada de Arduino-ESP32 [10].

## 8. Desarrollo del programa del receptor

1. Configurar las salidas para que el arranque no produzca movimiento.
2. Inicializar y comprobar la comunicación.
3. Validar los paquetes y copiar el último válido a una cola o buzón.
4. Procesar las órdenes fuera del callback de radio.
5. Supervisar habilitación, datos recientes y fallos.
6. Actualizar los dos motores de pasos sin bloquear el programa.
7. Actualizar el motor DC con límites de tiempo y protecciones.
8. Publicar diagnósticos breves por serial.

Los callbacks de ESP-NOW se ejecutan en la tarea de Wi-Fi; deben ser breves [2]. No ejecutar recorridos de motores, esperas o impresiones largas dentro de ellos. Para compartir datos entre tareas, usar una cola o sincronización apropiada; declarar una estructura como `volatile` no garantiza una copia coherente de todos sus campos.

### Estados mínimos

| Estado | Comportamiento |
| --- | --- |
| INICIALIZANDO | Salidas de movimiento inactivas; comprobar configuración |
| DESARMADO | Recibe datos y muestra diagnóstico; no ejecuta movimientos |
| REFERENCIANDO | Hace homing limitado, solo por solicitud deliberada |
| ARMADO | Acepta órdenes de movimiento válidas |
| ENLACE_PERDIDO | Detiene órdenes y exige rearme |
| FALLO | Bloquea movimientos afectados hasta resolver la causa |

El receptor debe arrancar **desarmado**. No debe empezar un recorrido de homing automáticamente al reiniciar.

Para armar: configuración válida, referencia conocida cuando se requiera, entradas neutrales, datos recientes y una acción deliberada de habilitación. Tras recuperar enlace o reiniciarse el guante, exigir liberar y volver a accionar la habilitación; no basta con recibir una bandera que permanecía activa.

### Pérdida de comunicación

Propuesta inicial: declarar enlace perdido tras **250 ms sin un paquete de control nuevo y válido**. Este valor debe verificarse en el equipo.

Al perder el enlace:

- Detener el motor de la garra.
- Llevar la orden de ambos ejes a cero y ejecutar la parada prevista para la mecánica.
- Descartar órdenes pendientes y desarmar.
- Evitar que una rampa anterior continúe un recorrido largo.
- Mantener o retirar excitación de los motores de pasos según la política mecánica confirmada.

**Quitar la excitación del eje Y puede dejar caer el brazo por gravedad.** El estado eléctrico de retención y la necesidad de freno o contrapeso deben definirse para el mecanismo real. No confundir “no generar más movimiento” con “desenergizar todos los drivers”.

## 9. Control de los dos motores paso a paso

### 9.1 Seleccionar la interfaz real

- Si el driver usa STEP/DIR, programar pulsos de paso, dirección y, cuando corresponda, habilitación.
- Si utiliza secuencias de bobinas, implementar el controlador correspondiente.
- No suponer que todos los motores o drivers se conectan como un A4988.

La compatibilidad del driver con las señales de 3.3 V y el ajuste de corriente deben verificarse antes de accionar los motores.

### 9.2 Convertir grados a pasos

Para cada eje, definir:

```text
pasos_por_vuelta_salida =
    pasos_completos_por_vuelta_motor
    × microsteps_por_paso
    × vueltas_motor_por_vuelta_salida

pasos_por_grado = pasos_por_vuelta_salida / 360

velocidad_pasos_s = velocidad_grados_s × pasos_por_grado
```

En esta convención, una reducción en la que el motor gira cinco vueltas por cada vuelta de salida usa un factor 5. Estos parámetros pueden ser diferentes para Z e Y.

**No asumir 200 pasos/vuelta, microstepping 1/16 ni transmisión directa sin comprobarlos.**

### 9.3 Velocidad, aceleración y posición

Cada eje necesita:

- Velocidad máxima.
- Aceleración y desaceleración.
- Inversión configurable del sentido.
- Rango angular permitido.
- Referencia inicial.
- Tiempo y recorrido máximos de homing, si lo hay.
- Ancho mínimo de pulso y tiempos de dirección exigidos por el driver.

AccelStepper es una opción para una primera versión de velocidad moderada [6]. Se debe verificar cómo se utiliza:

- `run()` implementa movimiento hacia una posición con aceleración.
- `runSpeed()` genera movimiento a la velocidad establecida y no añade por sí mismo una rampa.
- Si se usa control por velocidad, implementar la rampa expresamente o elegir una biblioteca que la proporcione.
- Atender los dos motores con suficiente frecuencia y medir que BLE, radio, TFT y serial no degraden los pulsos.

Aumentar la complejidad con temporizadores o tareas adicionales solo si las pruebas muestran que es necesario.

Los límites por software necesitan una referencia física conocida. Contar pasos sin encoder estima posición, pero no detecta pasos perdidos. No declarar que existe realimentación de posición solo porque se cuentan pulsos.

Para detenerse antes de un límite, considerar también la distancia de frenado; comprobar únicamente que aún no se ha alcanzado el ángulo máximo no es suficiente.

## 10. Control del motorreductor mediante puente H

Implementar una función con tres órdenes: `ABRIR`, `CERRAR` y `DETENER`.

La combinación de pines, el uso de PWM y el significado de frenado o rueda libre deben salir del datasheet del puente H seleccionado. Los niveles IN1/IN2 no se deben copiar de otro módulo suponiendo que son universales.

Parámetros necesarios:

- Pines y polaridades.
- Frecuencia y resolución PWM compatibles con el driver.
- Potencia inicial de prueba.
- Tiempo máximo continuo de accionamiento.
- Pausa/secuencia para invertir sentido.
- Entradas de límite o realimentación disponibles.

En Arduino-ESP32 3.x cambió la API LEDC respecto de 2.x; usar la API correspondiente a la versión elegida, sin mezclar ejemplos [4][5]. La orden de detener debe tener prioridad sobre abrir o cerrar.

Al alcanzar el tiempo máximo, detener y exigir soltar el control antes de permitir un nuevo movimiento. No reiniciar ese temporizador por cada paquete recibido ni permitir que una orden mantenida encadene movimientos indefinidamente.

## 11. Protocolo ESP-NOW propuesto

La comunicación inicial será unidireccional para el control: guante → robot. La confirmación de entrega a nivel de radio no demuestra que el mecanismo ejecutó una orden [2]. Si se necesita mostrar en la TFT “robot ejecutando” o “robot en fallo”, añadir un mensaje de estado desde el receptor.

### 11.1 Configuración

- Iniciar Wi-Fi en modo estación antes de inicializar ESP-NOW [1][2].
- Obtener las MAC STA reales de ambas placas.
- Usar envío unicast al receptor conocido.
- Configurar el mismo canal en ambas placas.
- Mantener el paquete pequeño.
- Comprobar los resultados de inicialización y envío.
- Limitar el número de envíos pendientes; no acumular comandos antiguos.

### 11.2 Paquete de control versión 1

Propuesta: formato fijo de **18 bytes**, serializado campo por campo en little-endian para valores de varios bytes. Los campos con signo usan complemento a dos. No enviar una estructura C++ cruda dependiendo de su relleno de memoria.

| Campo | Tipo | Bytes | Significado |
| --- | --- | --- | --- |
| `magic` | uint16_t | 2 | Identificador fijo del protocolo, propuesta 0x4752 |
| `version` | uint8_t | 1 | 1 |
| `flags` | uint8_t | 1 | Bit 0: habilitación; bit 1: modo ROBOT; bit 2: IMU válida |
| `session_id` | uint32_t | 4 | Identificador nuevo en cada arranque del emisor |
| `sequence` | uint32_t | 4 | Contador de paquetes |
| `command_z` | int16_t | 2 | Velocidad normalizada entre -1000 y 1000 |
| `command_y` | int16_t | 2 | Velocidad normalizada entre -1000 y 1000 |
| `grip` | int8_t | 1 | -1 abrir; 0 detener; 1 cerrar |
| `reserved` | uint8_t | 1 | 0 |

Los bits no utilizados de `flags` deben ser cero. En el receptor, convertir cada comando normalizado a la velocidad máxima configurada para ese eje.

### 11.3 Validación y vigencia

Antes de ejecutar una orden:

1. Comprobar MAC de origen, longitud, identificador y versión.
2. Rechazar banderas reservadas y valores fuera de rango.
3. Comprobar sesión y secuencia.
4. Rechazar duplicados y paquetes anteriores, considerando el desbordamiento del contador.
5. Actualizar la vigencia con el reloj local del receptor solo al aceptar datos nuevos.
6. Mantener el robot desarmado si cambia la sesión del emisor.
7. Exigir habilitación, modo ROBOT e IMU válida para mover.

Un paquete inválido o repetido no debe renovar el temporizador de enlace. No comparar directamente los valores de `millis()` de ambas placas: sus relojes no tienen el mismo origen.

Al cambiar la sesión, restablecer el seguimiento de secuencia, descartar movimiento y completar el procedimiento de rearme. Para una primera versión, el filtrado por MAC limita la recepción esperada, pero no equivale a autenticación criptográfica; el cifrado unicast puede añadirse según el alcance.

## 12. Temporización y parámetros iniciales

Los siguientes valores son **puntos de partida propuestos**, no prestaciones garantizadas:

| Parámetro | Valor inicial propuesto |
| --- | --- |
| Lectura y procesamiento de IMU | Cada 10 ms, si el modelo y configuración lo permiten |
| Envío de control ESP-NOW | Cada 20 ms |
| Detección de enlace perdido | 250 ms desde el último paquete nuevo válido |
| Diagnóstico periódico por serial | Cada 200 ms |
| Actualización de TFT | Cada 100–200 ms |
| Velocidades/aceleraciones de motores | Por determinar según mecánica y pruebas |
| Zona muerta y ganancias | Por determinar con lecturas reales |
| Tiempo máximo de garra | Por determinar con el mecanismo real |

El servicio de pulsos de los motores debe ser mucho más frecuente que el envío de paquetes; no generar un paso únicamente cuando llega un mensaje.

Usar programación no bloqueante con `millis()`, `micros()` o el planificador apropiado. Evitar bucles que terminen todo un movimiento antes de volver a revisar enlace y controles. Las restas de tiempo deben contemplar el desbordamiento de los contadores.

La pantalla debe actualizarse sin bloquear el control. No seleccionar todavía una biblioteca TFT por su tamaño o apariencia; se necesita el modelo del controlador.

## 13. Procedimiento de implementación y pruebas

No integrar todo de una sola vez. Cada fase debe dejar una observación verificable.

| Fase | Trabajo | Criterio para continuar |
| --- | --- | --- |
| 1. Hardware y versiones | Completar ficha, pinout y entorno | Componentes críticos identificados; configuración sin conflictos |
| 2. Dos placas por USB | Cargar diagnóstico serial en cada ESP32 | Ambas ejecutan el programa y se conocen sus MAC |
| 3. MPU | Lecturas, calibración y selección de ejes | Mano quieta produce orden cero; cada gesto activa el eje previsto |
| 4. ESP-NOW sin motores | Enviar órdenes y mostrar recepción | Canales, datos y secuencias correctos; detectar pérdida de enlace |
| 5. Motor DC aislado | Abrir, cerrar y detener a baja potencia | Sentidos correctos y parada por controles, límite y timeout |
| 6. Motor Z aislado | Verificar driver, pasos, sentido y referencia | Movimiento limitado, suave y repetible en condiciones de prueba |
| 7. Motor Y aislado | Verificar referencia y soporte de carga | Movimiento y parada sin caída ni sobrecarga observada |
| 8. Receptor completo | Dos ejes y garra con órdenes de prueba | Atiende todos los motores y supervisa límites durante el movimiento |
| 9. Control desde guante | Aplicar mapeo, ganancias y habilitación | Gestos y órdenes corresponden con movimientos esperados |
| 10. Air Mouse BLE | Integrar código existente y selección de modo | Movimiento y tres botones funcionan; modo MOUSE desarma robot |
| 11. TFT | Mostrar modo, calibración y estado disponible | Pantalla no altera pulsos ni recepción |
| 12. Ensayo integrado | Probar uso, fallos y recuperación | Cumple los criterios siguientes y documenta resultados |

### Pruebas de fallo necesarias

- Apagar el guante mientras el robot se mueve.
- Reiniciar cada ESP32 por separado.
- Recuperar el enlace con la habilitación todavía presionada: no debe rearmarse solo.
- Mantener la mano quieta y observar si se producen órdenes residuales.
- Desconectar o simular fallo del MPU.
- Intentar superar límites de ambos ejes.
- Mantener abrir o cerrar más del tiempo permitido.
- Activar abrir y cerrar simultáneamente.
- Cambiar de ROBOT a MOUSE durante movimiento.
- Mantener el clic central y cambiar de modo: no debe quedar presionado en la computadora.
- Desconectar BLE y verificar el comportamiento previsto de ESP-NOW.
- Verificar que no se ejecute movimiento automático después de un reinicio.

Estas pruebas corresponden al montaje real. Compilar correctamente no demuestra que un motor tenga fuerza suficiente, que no pierda pasos o que una garra limite la fuerza.

## 14. Reglas para generar el código

1. Usar esta versión del alcance: **Z + Y + garra de tres dedos**.
2. Separar emisor y receptor en dos sketches.
3. Programar para la placa y versión de Arduino-ESP32 que se hayan confirmado.
4. Mantener toda asignación de pines y parámetros ajustables en los archivos de configuración.
5. Seleccionar bibliotecas compatibles y registrar sus versiones.
6. Usar comentarios breves en español y mensajes seriales comprensibles.
7. Evitar números de pin, ganancias y límites dispersos por el programa.
8. Rechazar configuraciones incompletas antes de habilitar salidas.
9. Permitir una compilación de diagnóstico sin motores para avanzar con datos pendientes.
10. No llamar “listo para cargar y mover” a un código con pines o parámetros por completar.
11. Reutilizar el Air Mouse real cuando se proporcione; explicar los cambios introducidos.
12. Conservar neutralidad y desarme durante arranque, calibración y fallos.
13. Comprobar que las dos copias del protocolo sean idénticas.
14. No introducir traslación por altura ni articulaciones adicionales.
15. No sustituir motores por servos por conveniencia del ejemplo.
16. Documentar las comprobaciones realmente ejecutadas.

## 15. Encargo reutilizable para generar los programas

Copiar este encargo junto con el documento y la ficha de hardware completada:

> Desarrolla en Arduino IDE el firmware del proyecto descrito en esta guía. Entrega dos proyectos: Guante_Emisor y Robot_Receptor, con sus archivos de configuración, el protocolo idéntico en ambos y un README.
>
> El sistema tiene dos ESP32 comunicadas por ESP-NOW. La ESP32 del guante lee el MPU y los controles, y conserva el Air Mouse BLE con clic izquierdo, derecho y central. El robot usa exactamente dos motores paso a paso: uno gira la base alrededor de Z y otro inclina el brazo alrededor de Y. Un motorreductor DC abre y cierra la garra subactuada de tres dedos mediante el puente H especificado.
>
> Utiliza los componentes y conexiones confirmados en la ficha. Respeta las decisiones pendientes: no inventes modelos, pinout, límites, corrientes ni relación de transmisión. Si falta un dato necesario para mover el mecanismo, entrega primero una versión de diagnóstico con salidas deshabilitadas y enumera qué falta para activarlas.
>
> Implementa lectura y calibración del MPU, mapeo configurable de ejes, filtrado, zona muerta, ganancias independientes, antirrebote, estados de habilitación y cambio de modo. Aplica la estrategia de control que finalmente se confirme; no confundas velocidad con posición.
>
> En el receptor, valida los paquetes, procesa fuera del callback y atiende los dos motores sin bloquear. Incluye rampas apropiadas, referencia, límites, timeout de comunicación y protección temporal del motor DC. La retención del eje Y debe seguir la política mecánica confirmada. No produzcas movimiento automático al arrancar o recuperar enlace.
>
> Usa las APIs de la versión elegida de Arduino-ESP32 y las bibliotecas documentadas. Explica qué parámetros se deben ajustar, cómo leer las MAC, qué programa cargar en cada placa y cómo probar cada fase. Identifica por separado lo compilado, lo probado físicamente y lo que sigue pendiente.

## 16. Criterios de entrega del firmware

El conjunto de programas estará preparado para revisión cuando:

- Los dos proyectos compilen para las placas y versiones documentadas.
- El pinout y la ficha correspondan al montaje.
- Se reciban órdenes válidas y se rechacen mensajes incorrectos o antiguos.
- Cada eje tenga el sentido, la conversión a pasos y los límites comprobados.
- La garra abra, cierre y se detenga sin mantener accionamiento indefinido.
- El mecanismo se detenga ante pérdida de órdenes y requiera rearme.
- El Air Mouse conserve sus tres botones y el mapeo confirmado.
- La calibración termine y el reposo no genere movimiento apreciable.
- Los estados y errores se puedan reconocer por serial y, si está integrada, por TFT.
- El README permita cargar y probar cada ESP32 de forma independiente.

**Primer paso práctico:** identificar motores y drivers, completar conexiones y recuperar el sketch funcional del Air Mouse. Con eso se puede convertir esta especificación en los dos programas ajustados al hardware.

## 17. Referencias técnicas

Las referencias sustentan las restricciones de componentes y APIs. La arquitectura, el protocolo de 18 bytes, los modos y los valores de temporización son propuestas de este documento. Consultar la documentación de la versión seleccionada al generar el firmware; los enlaces “latest” y “stable” pueden cambiar.

1. Espressif. [ESP-NOW en Arduino-ESP32](https://docs.espressif.com/projects/arduino-esp32/en/latest/api/espnow.html).
2. Espressif. [ESP-NOW: funcionamiento, envío, recepción y callbacks](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/network/esp_now.html).
3. Espressif. [Coexistencia de radio en ESP32](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-guides/coexist.html).
4. Espressif. [Migración de Arduino-ESP32 2.x a 3.0](https://docs.espressif.com/projects/arduino-esp32/en/latest/migration_guides/2.x_to_3.0.html).
5. Espressif. [API LEDC para PWM](https://docs.espressif.com/projects/arduino-esp32/en/latest/api/ledc.html).
6. Mike McCauley. [Referencia de AccelStepper](https://www.airspayce.com/mikem/arduino/AccelStepper/classAccelStepper.html).
7. Espressif. [Datasheet ESP32-WROOM-32](https://documentation.espressif.com/esp32-wroom-32_datasheet_en.html).
8. TDK InvenSense. [Especificación MPU-6000/MPU-6050](https://invensense.tdk.com/wp-content/uploads/2015/02/MPU-6000-Datasheet.pdf). Aplicable si se confirma ese modelo.
9. Espressif. [Guía de hardware ESP32: ADC y restricciones](https://docs.espressif.com/projects/esp-hardware-design-guidelines/en/latest/esp32/schematic-checklist.html).
10. T-vK. [ESP32-BLE-Mouse](https://github.com/T-vK/ESP32-BLE-Mouse). Referencia de biblioteca; verificar la utilizada por el sketch existente.

**Fuente del alcance del proyecto:** decisiones de esta conversación y video adjunto `43526.mp4`. Las propuestas de implementación no sustituyen las especificaciones de los motores, drivers ni de la mecánica.

