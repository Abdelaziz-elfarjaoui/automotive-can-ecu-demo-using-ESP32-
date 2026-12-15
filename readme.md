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


CAN Frame Protocol

CAN ID,Direction,DLC,Payload (DATA[0]),Description
0x100,ECU 1 ➔ ECU 2,1,0x00 – 0xFF,Measured temperature in °C (integer)
0x101,ECU 2 ➔ ECU 1,1,0x01 (ON) / 0x00 (OFF),Cooling fan / relay state feedback


###🛠️ Hardware  

Components
- 2× ESP32 DevKit V1 (using built-in TWAI controller)
- 2× SN65HVD230 CAN Transceiver modules (3.3 V)
- 1× LM35 Analog Temperature Sensor ($10\text{ mV}/^\circ\text{C}$)
- 1× 1-Channel Relay Module (active-LOW)
- 1× DC Cooling Fan + External DC Power Supply
- 2× $100\,\Omega$ Termination Resistors (placed across CAN_H and CAN_L at each bus end)


#### 🔌 Wiring Summary

* **ECU 1 (`Code_for_ECU1.ino`)**
  * **LM35:** `VCC` ➔ `5V`, `VOUT` ➔ `GPIO34`, `GND` ➔ `GND` (ESP32 #1)
  * **SN65HVD230 #1:** `VCC` ➔ `3.3V`, `GND` ➔ `GND`, `CTX` ➔ `GPIO5`, `CRX` ➔ `GPIO21` (ESP32 #1)
* **Common CAN Bus**
  * **Differential Lines:** `H` ↔ `H` (`CAN_H`) and `L` ↔ `L` (`CAN_L`) between both transceivers, with a **$100\,\Omega$ termination resistor** across `CAN_H` and `CAN_L` at each end
  * **Common Ground:** Direct `GND` wire linking `ESP32 #1` and `ESP32 #2`
* **ECU 2 (`Code_for_ECU2.ino`)**
  * **SN65HVD230 #2:** `VCC` ➔ `3.3V`, `GND` ➔ `GND`, `CTX` ➔ `GPIO5`, `CRX` ➔ `GPIO21` (ESP32 #2)
  * **Relay Module:** `IN` ➔ `GPIO26`, `GND` ➔ `GND` (ESP32 #2), `VCC` ➔ adapted supply (`3.3V` / `5V`)
  * **DC Cooling Fan:** `Fan (+)` ➔ `Relay NO` (`Relay COM` ➔ `DC PSU +`), `Fan (-)` ➔ `DC PSU (-)`
```[cite: 1, 6, 7, 9, 12]


##### ⚙️ Control Logic & Safety

* **Threshold Rule:** If $T > 10\,^\circ\text{C}$ (demo threshold; adjust to your target operating threshold, e.g., $30\text{–}40\,^\circ\text{C}$ for real use), the relay activates (`LOW`, active-LOW module) and turns the fan **ON**; otherwise it remains **OFF**[cite: 9, 13].
* **Failsafe Timeout:** If ECU 2 receives no valid CAN frames for **5 seconds**, the relay automatically opens (`HIGH`) and turns the fan **OFF** to place the system in a safe idle state[cite: 9, 13].

###### Demo

![The results with the First ECU_Temp](ecu_temp.jpeg)

![The results with the second ECU_Fan](fan.jpeg)


👥 Authors & Context

Institution: Faculté des Sciences et Techniques de Fès (FST Fès) — Université Sidi Mohamed Ben Abdellah (2026–2027)

team:
Abdelaziz ELfargaoui,
Hamza Ech-Chariy,
Doha El Bachiri,
Aicha Ameziane,
Moussa Camara,   
Majida Elhakmaoui, 
Wondé Mara

engineering students 

Gmail 
abdelazizelfarjaoui@gmail.com
