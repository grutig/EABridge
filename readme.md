# ESP32 Firmware – EABridge

Firmware per ESP32 che acquisisce eventi digitali da un ricevitore RF (RX480E) e li trasmette via **Bluetooth Low Energy (BLE)** tramite notifiche.

Il dispositivo funziona come **BLE peripheral / notifier** e invia:
- eventi trigger (4 ingressi digitali)
- heartbeat periodico

Pensato per essere letto da una app mobile (Android / Wear OS) o da un gateway.

---

## Funzionalità

- BLE advertising automatico
- 4 ingressi digitali (eventi RF)
- Notifiche BLE real-time
- Heartbeat ogni 5 minuti
- LED di stato (blink 1Hz)
- Ri-advertising automatico dopo disconnessione

---
## Hardware

Pin mapping


|Segnale|GPIO|
|:---:|:---:|
|D0|34|
|D1|35|
|D2|32|
|D3|33|
|LED|2|

Note

GPIO 34–35 sono input only

logica HIGH = evento

LED lampeggia per indicare firmware attivo

LOG su seriale con baud rate 115200

## Licenza

&copy; Giorgio Rutigliano, 2026, Tutti i diritti riservati

License: CC BY-NC-SA 4.0
This work is licensed under the Creative Commons
Attribution-NonCommercial-ShareAlike 4.0 International License.
Commercial use is NOT permitted.
 