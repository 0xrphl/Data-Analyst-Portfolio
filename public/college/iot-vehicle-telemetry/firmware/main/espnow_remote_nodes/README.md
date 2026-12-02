# Remote ESP-NOW Transmitter Nodes (Standalone ESP32 DevKit V1 Sketches)

> **IMPORTANT — NOT FLASHED TO THE MAIN LILYGO T-SIM7672G (`main/main.ino`)**
> Each subfolder below is a standalone Arduino sketch for a **separate ESP32 DevKit V1** board mounted remotely on the Electric Delta-Kart.
> Because each `.ino` resides in its own subdirectory, Arduino IDE **ignores** these files when compiling and flashing `main/main.ino` onto the LilyGO T-SIM7672G receiver.

## Hardware & ESP-NOW Wireless Network Summary

| Node | Board | Sensor & Pinout | Transmitter MAC | Target Receiver (LilyGO T-SIM7672G STA) | Wi-Fi Ch | Telemetry Payload |
|---|---|---|---|---|---|---|
| **Node 1 (Current)** | DOIT ESP32 DevKit V1 | **ACS758** Hall Current Sensor (`OU1 -> GPIO 34`, `VCC -> 3V3`, `GND -> GND`, `IP+/IP-` in series with traction load) | Dynamic / Auto-routed (bindable via `/cal`) | `28:84:85:38:CB:C4` | `1` | 4-byte `float` Amperes (`A`) every `250 ms` |
| **Node 2 (Velocity / $\dot{\theta}$)** | DOIT ESP32 DevKit V1 | **Hall-Effect Magnetic Sensor** (`DO -> GPIO 27`, `VCC -> 3V3`, `GND -> GND`, Wheel $D = 0.80\text{ m}$) | **`B8:BB:11:58:B6:48`** (pre-bound in `main/sensors/espnow_receiver.h`) | `28:84:85:38:CB:C4` | `1` | 4-byte `float` Linear Speed (`km/h`) every `1000 ms` -> LilyGO computes $\dot{\theta}$ (`rad/s`) & $\theta$ (`°`) |

## Folders
- `node1_acs758_current_tx/node1_acs758_current_tx.ino` — Flash to **ESP32 DevKit #1** (ACS758 amperage transmitter).
- `node2_wheel_velocity_theta_tx/node2_wheel_velocity_theta_tx.ino` — Flash to **ESP32 DevKit #2** (wheel speed & angular velocity $\dot{\theta}$ transmitter).

## Receiver Integration
The main LilyGO T-SIM7672G receives packets from both boards simultaneously via `main/sensors/espnow_receiver.h` while operating in `WIFI_AP_STA` mode on **Channel 1** (`Kart-Cal-Lab` AP at `192.168.4.1`).
