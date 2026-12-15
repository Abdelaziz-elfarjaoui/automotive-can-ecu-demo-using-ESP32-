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


🛠️ Hardware & Wiring

Components
- 2× ESP32 DevKit V1 (using built-in TWAI controller)
- 2× SN65HVD230 CAN Transceiver modules (3.3 V)
- 1× LM35 Analog Temperature Sensor ($10\text{ mV}/^\circ\text{C}$)
- 1× 1-Channel Relay Module (active-LOW)
- 1× DC Cooling Fan + External DC Power Supply
- 2× $100\,\Omega$ Termination Resistors (placed across CAN_H and CAN_L at each bus end)

Pinout Connections
ECU 1 (Acquisition & TX),Pin,Peripheral / Bus
ESP32 #1,5V / GPIO34 / GND,LM35 (VCC / VOUT / GND)
ESP32 #1,3.3V / GND / GPIO5 / GPIO21,SN65HVD230 #1 (VCC / GND / CTX / CRX)

ECU 2 (RX & Actuation),Pin,Peripheral / Bus
ESP32 #2,3.3V / GND / GPIO5 / GPIO21,SN65HVD230 #2 (VCC / GND / CTX / CRX)
ESP32 #2,GPIO26 / GND,Relay Module (IN / GND)
Relay,COM / NO,DC Power Supply (+) ➔ DC Fan (+)

⚙️ Control Logic & Safety
Threshold Rule: If $T > 10\,^\circ\text{C}$ (demo threshold) you can use whatever you want for the threshold , the relay triggers (LOW) and turns the fan ON.
Failsafe Timeout: If ECU 2 receives no valid CAN frames for 5 seconds, the relay automatically opens (HIGH) to place the system in a safe idle state.

Demo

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
