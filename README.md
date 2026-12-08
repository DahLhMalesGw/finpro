# Electronic Appliance Simulation: Stand Mixer (Appliance #3)

Final Project for **ENCE612003 – Basic Programming** (2026/2027 Term 1 / Gasal)  
Department of Electrical Engineering – Computer Engineering (International Class), Universitas Indonesia

## Group Members
* **Group:** 9
* **Members:**
  1. Muhammad Rafka Adiwiguna – 2606779470
  2. [Member 2 Full Name] – [Student ID / NPM]
  3. [Member 3 Full Name] – [Student ID / NPM]

## Theme & Overview
This program simulates the operation of an everyday **Electric Mixer** (Appliance #3) written in C. It models realistic appliance states, user control inputs, real-time countdown simulation, physical safety interlocks, and energy consumption tracking using `struct`, `union`, `enum`, pointers, arrays, and strings.

## Key Features (Based on EMAS3 Specifications)
* **Text-Based Control Panel:** Interactive menu loop allowing users to inspect real-time mixer status (power, active mode, speed/turbo setting, remaining time, and safety state) and trigger controls until turned off.
* **Simulated User Inputs & Modes:**
  * **Power Button:** Toggles the mixer between `OFF` and `READY` states (or stops active operation).
  * **Speed Control (Levels 1–5) & Mixing Duration:** Configures standard mixing speed and timer in seconds (`MIXING` mode).
  * **Turbo Button:** Activates high-power boost mode (`TURBO` mode) for short bursts.
* **Second-by-Second Time Simulation:** Advances operation one second at a time, decrementing remaining time and automatically returning to `READY` when the timer finishes.
* **Mandatory Safety Conditions:**
  1. **Bowl Not Attached:** Prevents the mixer from starting or immediately halts operation if the mixing bowl is detached.
  2. **Dough Too Heavy:** Prevents or stops operation if the dough load exceeds the safe weight threshold for the selected speed level or Turbo mode.
* **Usage History & Energy Statistics:** Logs every completed or stopped session (mode, setting, duration) into an array of structs and calculates total uses, total runtime, and estimated energy consumption in **kWh** ($\text{Power (W)} \times \text{Time (h)} / 1000$).
