# GlowThrone
A personal project to make drumsets glow with each hit. This is still an idea/prototype and is **not yet tested on any hardware!!**.

All progress on the project's code will be hosted here, and the user guide will probably live on this README file.

If you want your drumset to glow you'll need:
- 🤖 A microcontroller: Arduino Mega, ESP32, or (probably, it's still WIP) STM32
- 🥁 Piezoelectric sensors/discs: one for each drum you want to glow (cymbals will be considered but I think they won't work)
- 💈 Resistors: to discharge the sensors, wired in parallel
- 🚥 LED strips: one for each drum (or maybe we can make a solution for a big one that can be controlled by lenth)
- ⚡ A power 5V source: A battery 🪫, power supply or cable 🔌, one for the microcontroller and one for the LEDs