# Resumen de la conversación

## Proyecto

Se está desarrollando un guante que funciona como Air Mouse Bluetooth para una computadora y como control inalámbrico de un mecanismo robótico mediante ESP-NOW.

El sistema usa dos ESP32: una en el guante y otra en el robot. El mecanismo tendrá dos motores paso a paso: uno para girar la base alrededor de Z y otro para inclinar el brazo alrededor de Y. Un motorreductor DC abrirá y cerrará una garra subactuada de tres dedos. No se incluirá rotación alrededor de X.

## Cambios al código del mouse

La usuaria compartió un programa con MPU6050 y tres botones. Se reorganizó para que el MPU se active y calibre al encender, sin depender de que la computadora esté conectada por Bluetooth. También se sustituyeron las esperas de los clics por temporización con millis() y se estableció un intervalo nominal de lectura de 10 ms.

El giro Z del MPU mueve el cursor horizontalmente y el giro X lo mueve verticalmente. Los botones están en GPIO 32, 33 y 25 para clic izquierdo, derecho y central. El clic central puede mantenerse presionado.

Se explicó que la zona muerta descarta velocidades de giro pequeñas para reducir movimiento por ruido. Su valor quedó en 0.02 rad/s. SPEED multiplica la respuesta del cursor; la usuaria lo ajustó finalmente a 9.0.

La versión modificada del mouse funcionó inicialmente. Al incorporar ESP-NOW se reportó que el cursor se movía más lento; esto quedó pendiente de revisar.

## Comunicación entre las ESP32

Se confirmó el uso de ESP32-WROOM-32 y Arduino-ESP32 versión 3.3.12. Se obtuvo la MAC de la receptora: E0:8C:FE:61:41:40.

Se prepararon dos programas: el guante envía lecturas del MPU como texto cada 200 ms por ESP-NOW y la receptora las muestra en su monitor serial. Ambas placas usan el canal 1. El monitor se configura a 115200 baud.

La usuaria conectó cada placa a un puerto USB diferente y confirmó que la receptora sí recibía los datos del MPU. No consta una confirmación explícita de la prueba con el Bluetooth de la computadora desconectado. Todavía no se controlan motores con esos mensajes.

## Problemas encontrados

- Una ESP32 presentó repetidamente el error de carga «No serial data received». Se revisaron puertos y se intentó entrar manualmente al modo de carga con BOOT y EN. Otra placa sí permitió cargar con el mismo cable y computadora, por lo que se continuó con la funcional. No se determinó la falla exacta de la placa problemática.
- Un error por ausencia de setup() y loop() se resolvió usando un sketch completo.
- Al combinar Bluetooth y ESP-NOW, el programa resultó demasiado grande para la partición inicial. Se indicó seleccionar ESP32 Dev Module y Huge APP en Partition Scheme. Después la usuaria confirmó que compiló y cargó. La capacidad física de flash no se verificó en la conversación.
- Se aclaró que los mensajes del guante y los de la receptora se observan en sus respectivos puertos COM, y que los mensajes de arranque vuelven a aparecer al pulsar EN.

## Drivers y motores

Inicialmente se mostró un puente H L298N. Posteriormente la usuaria decidió usar módulos TB6612FNG, identificados como SparkFun ROB-14450, para los motores paso a paso.

Para la conexión bipolar de un motor de seis cables se utilizarán cuatro: los extremos de las dos bobinas. Las dos derivaciones centrales quedarán desconectadas y aisladas individualmente. Es necesario identificar los cables; no se confirmó una asignación por colores.

Un módulo TB6612FNG completo se utilizaría por cada motor paso a paso: una bobina en AO1/AO2 y la otra en BO1/BO2. La compatibilidad eléctrica sigue pendiente de comprobar con el modelo y corriente del motor. El TB6612FNG no regula automáticamente la corriente de las bobinas. Los 12 V que aparecían en el esquema no se confirmaron como alimentación adecuada.

El sensor de flexibilidad se planteó para controlar la apertura y cierre de la garra, pero todavía no se ha probado ni definido su conexión.

## Situación actual y siguiente paso

La usuaria informó que, por un problema de soldadura y algo del código, actualmente no funcionan el MPU ni el mouse. Decidió avanzar primero con los motores.

El siguiente paso será probar un motor por separado desde el monitor serial de la ESP32 receptora, sin depender del guante. Para preparar conexiones y código faltan el modelo o etiqueta del motor, los datos de la fuente y confirmar si hay multímetro para identificar las bobinas. Después se probarán los demás actuadores y se integrará el control inalámbrico.

La usuaria necesita guía clara, concreta y paso a paso, con pruebas pequeñas antes de integrar todo.
