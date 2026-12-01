# Parche necesario para ESP32_BLE_Mouse (T-vK) con Arduino-ESP32 3.x

La biblioteca original (https://github.com/T-vK/ESP32-BLE-Mouse, v0.3.1) NO compila con el core ESP32 3.x:
`cannot convert 'std::string' to 'String'`. Fix (2 líneas en `BleMouse.cpp`, función `taskServer`):

```cpp
BLEDevice::init(bleMouseInstance->deviceName.c_str());
...
bleMouseInstance->hid->manufacturer()->setValue(bleMouseInstance->deviceManufacturer.c_str());
```

Aplicado el 2026-12-01 en la computadora de la usuaria (`OneDrive\Documentos\Arduino\libraries\ESP32_BLE_Mouse`).
Compilación verificada con `arduino-cli` 1.5.1: `--fqbn esp32:esp32:esp32 --board-options PartitionScheme=huge_app` (ESP32 Dev Module; el board "esp32doit-devkit-v1" no acepta PartitionScheme por CLI), core 3.3.2 → 1.66 MB (52 %).
Subida: `arduino-cli upload -p COM3 ...`.
