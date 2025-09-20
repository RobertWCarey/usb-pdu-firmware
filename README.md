# USB Power Distribution Unit Firmware (2-0024)

Firmware for an ESP32-powered USB power distribution unit (PDU). It exposes a minimal
network-connected control interface to switch the 5V rail on individual USB ports. Wi-Fi
provisioning is done via Espressif's [Unified
Provisioning](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/provisioning/provisioning.html).

## Hardware
- Board: [3-0051 – 5V Supply Board](docs/schematic_3-0051_v1-0-0.pdf)

![3-0051](images/3-0051.png)

## Build & Flash (ESP-IDF ≥ 5.5 recommended)

> **Note:** This guide does not cover setting up ESP-IDF. Please refer to the
> [ESP-IDF Getting Started Guide](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/get-started/index.html)
> for detailed instructions.

1. In the ESP-IDF venv:
   ```bash
   idf.py set-target esp32
   idf.py build
   ```
2. Connect the board, then:
   ```bash
   idf.py flash monitor
   ```

## Provisioning
Provisioning applications are available for various platforms:

* Android:
    - [BLE Provisioning app on Play Store](https://play.google.com/store/apps/details?id=com.espressif.provble).
    - [SoftAP Provisioning app on Play Store](https://play.google.com/store/apps/details?id=com.espressif.provsoftap).
    - Source code on GitHub: [esp-idf-provisioning-android](https://github.com/espressif/esp-idf-provisioning-android).
* iOS:
    - [BLE Provisioning app on app store](https://apps.apple.com/in/app/esp-ble-provisioning/id1473590141)
    - [SoftAP Provisioning app on app Store](https://apps.apple.com/in/app/esp-softap-provisioning/id1474040630)
    - Source code on GitHub: [esp-idf-provisioning-ios](https://github.com/espressif/esp-idf-provisioning-ios)
* For all other platforms a python based command line tool is provided under "$IDF_PATH/tools/esp_prov"


## Dev Tips
- Format source code with clang-format:
  ```bash
  make format
  ```

## CI
Builds in CI run inside `espressif/idf:v5.5.1` and invoke `idf.py build`.

## License
[Apache 2.0](LICENSE)


