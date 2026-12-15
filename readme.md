# 🚗 CAN Bus Temperature Acquisition & Remote Cooling System (ESP32)

A classic automotive CAN bus prototype using two **ESP32** microcontrollers (via their integrated **TWAI** controllers) and **SN65HVD230** transceivers. **ECU 1** measures ambient temperature with an **LM35** sensor and broadcasts it over the CAN bus; **ECU 2** receives the data, compares it against a threshold, actuates a **DC cooling fan** via a relay, and returns a status acknowledgment.

---

## 🏗️ System Architecture & Wiring

![Complete CAN Bus Circuit Schematic](schema.jpeg)

```text
[LM35 Sensor] ──► [ESP32 #1 (ECU 1)] ──► [SN65HVD230]
                                               │
                                      ══ CAN_H / CAN_L ══  (100 Ω termination at both ends)
                                               │
[DC Fan + Relay] ◄── [ESP32 #2 (ECU 2)] ◄── [SN65HVD230]
