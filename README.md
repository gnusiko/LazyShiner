Home Distillation Controller (ATmega8)

Firmware written in C for automating the home distillation process. The system monitors temperature in real time and controls a heating element (hot plate or immersion heater) via a solid-state relay (SSR).


Features

Multiple Operating Modes: Pre-configured profiles for different batch 
volumes and preparation stages (6L wash, 20L wash, yeast starter, and malt mashing).
Mode Lock During Operation: Operating modes can only be selected before 
pressing the Start/Stop button to prevent accidental switching during a run.
Live Temperature Adjustment: Target temperature can be fine-tuned on the fly 
using the Up and Down buttons while the program is running.
Real-time Temperature Monitoring: Accurate temperature 
reading via a DS18B20 1-Wire digital sensor.
Heater Power Control: Mode-specific heating element control 
via a Solid-State Relay (SSR).
Visual Interface: Displays current temperature, target setpoint, 
and active mode on a 16x2 character LCD (HD44780).
Hardware Simulation: Includes a ready-to-run SimulIDE project 
file showing the complete pinout and wiring diagram.

Operating Modes

Mode          Name            Target Temp/Behavior            Description
6L        6L Wash DistillationVolume-tuned heating      Heating profile optimized for a 6-liter wash batch.


20L      20L Wash DistillationVolume-tuned heating      Heating profile optimized for a 20-liter wash batch.


YST      Yeast Rehydration     30 °C (adjustable)        Gentle warming for yeast activation. Note: Place the DS18B20 sensor                                                             directly on the yeast container or near/on the hot plate surface for                                                            accurate control.

MAS      Malt Saccharification 64 °C (adjustable)        Maintains mashing temperature for enzymatic starch conversion.


Controls

Mode Button: Cycles through 6L, 20L, YST, 
and MAS (active only before starting).
Start / Stop Button: Starts or stops the 
selected heating program.
Up / Down Buttons: Adjusts the target 
temperature setpoint during operation.



Hardware Components
                        Component                            Description / Model
                        Microcontroller                Microchip ATmega8 (DIP-28 or TQFP-32)
                        Temperature Sensor             Dallas DS18B20 (1-Wire)
                        Display                        LCD 1602 (16x2, HD44780 controller, 4-bit mode)
                        Actuator                       Solid-State Relay (SSR, e.g., SSR-40DA)
                        Controls                       4 tactile push buttons (Mode, Start/Stop, Up, Down)


MCU Configuration

Clock Frequency: 1 MHz (1,000,000 Hz, factory default internal RC oscillator)
Fuse Bits: Factory default (Low: 0xE1, High: 0xD9)


Simulation (SimulIDE)

A simulation file is included in the repository and in the Releases section:

1 Open the .simu / .sim1 file in SimulIDE.
2 Load the compiled firmware.hex into the ATmega8 component (or use the pre-loaded firmware).
3 Start the simulation to test temperature changes and relay switching.



  
