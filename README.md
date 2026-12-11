
Home Distillation & Mashing Controller (ATmega8)
Firmware written in C for automating home distillation and mashing processes. The system monitors temperature in real time and controls a heating element (hot plate or immersion heater) via a solid-state relay (SSR).
Features
Multiple Operating Modes: Pre-configured profiles for different batch volumes and preparation stages (6L wash, 20L wash, yeast starter, and malt mashing).
Mode Lock During Operation: Operating modes can only be selected before pressing the Start/Stop button to prevent accidental switching during a run.
Live Temperature Adjustment: Target temperature can be fine-tuned on the fly using the Up and Down buttons while the program is running.
Real-time Temperature Monitoring: Accurate temperature reading via a DS18B20 1-Wire digital sensor.
Heater Power Control: Mode-specific heating element control via a Solid-State Relay (SSR).
Visual Interface: Displays current temperature, target setpoint, and active mode on a 16x2 character LCD (HD44780).
Hardware Simulation: Includes a ready-to-run SimulIDE project file showing the complete pinout and wiring diagram.
Operating Modes
ModeNameTarget Temp / BehaviorDescription6L6L Wash DistillationVolume-tuned heatingHeating profile optimized for a 6-liter wash batch.20L20L Wash DistillationVolume-tuned heatingHeating profile optimized for a 20-liter wash batch.YSTYeast Rehydration30 °C (adjustable)Gentle warming for yeast activation. Note: Place the DS18B20 sensor directly on the yeast container or near/on the hot plate surface for accurate control.MASMalt Saccharification64 °C (adjustable)Maintains mashing temperature for enzymatic starch conversion.
Controls
Mode Button: Cycles through 6L, 20L, YST, and MAS (active only before starting).
Start / Stop Button: Starts or stops the selected heating program.
Up / Down Buttons: Adjusts the target temperature setpoint during operation.
Hardware Components
ComponentDescription / ModelMicrocontrollerMicrochip ATmega8 (DIP-28 or TQFP-32)Temperature SensorDallas DS18B20 (1-Wire, with 4.7kΩ pull-up resistor)DisplayLCD 1602 (16x2, HD44780 controller, 4-bit mode)ActuatorSolid-State Relay (SSR, e.g., SSR-40DA)Controls4 Tactile Push Buttons (Mode, Start/Stop, Up, Down)
MCU Configuration
Clock Frequency: 1 MHz (1,000,000 Hz, factory default internal RC oscillator)
Fuse Bits: Factory default (Low: 0xE1, High: 0xD9)
Simulation (SimulIDE)
A simulation file is included in the repository and in the Releases section:
Open the .simu / .sim1 file in SimulIDE to inspect the exact pinout and circuit schematic.
Load the compiled firmware.hex into the ATmega8 component (or run the pre-loaded firmware).
Start the simulation to test mode selection, live setpoint adjustment, and SSR switching.
Building & Flashing

Use code with caution.

License
This project is open-source and available under the MIT License.
