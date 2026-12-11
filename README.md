Home Distillation Controller (ATmega8)

Firmware written in C for automating the home distillation process. The system monitors temperature in real time and controls a heating element (hot plate or immersion heater) via a solid-state relay (SSR).


Features

Real-time Temperature Monitoring: Accurate temperature reading using a DS18B20 1-Wire digital sensor.
Heater Power Control: Smooth or threshold-based switching of an electric heater via a Solid-State Relay (SSR).
Visual Interface: Clear display of current temperature, target setpoints, and operating mode on a 16x2 character LCD (HD44780).
Operating Modes & Profiles: [Describe your modes here, e.g., Heating / Heads / Body / Tails or PID/Thermostat control].
Hardware Simulation: Includes a ready-to-run SimulIDE circuit file for testing without physical hardware.


Hardware Components
                        Component                            Description / Model
                        Microcontroller                Microchip ATmega8 (DIP-28 or TQFP-32)
                        Temperature Sensor             Dallas DS18B20 (1-Wire)
                        Display                        LCD 1602 (16x2, HD44780 controller, 4-bit mode)
                        Actuator                       Solid-State Relay (SSR, e.g., SSR-40DA)
                        Controls                       4 tactile push buttons


MCU Configuration

Clock Frequency: 1 MHz (1,000,000 Hz, factory default internal RC oscillator)
Fuse Bits: Factory default (Low: 0xE1, High: 0xD9)


Simulation (SimulIDE)

A simulation file is included in the repository and in the Releases section:

1 Open the .simu / .sim1 file in SimulIDE.
2 Load the compiled firmware.hex into the ATmega8 component (or use the pre-loaded firmware).
3 Start the simulation to test temperature changes and relay switching.



  
