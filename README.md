# Tankman · Mark 4

Tankman is the **mega sumo** branch of the Mark series. Its tracked drivetrain changes the chassis layout, wheel supports and space available for distance sensors.

**[Guía en español](wiki/Home.md) · [SolidWorks archive](mechanical/Tankman-4-SolidWorks.zip) · [STL parts](mechanical/stl) · [Armor DXF](mechanical/Armadura_sumo_tankman.DXF)**

<p align="center"><img src="wiki/images/tankman.png" width="360" alt="Tankman chassis with the interior drive layout visible"></p>

## What the prototype code does

The [Arduino sketch](firmware/Sumo_G4_tankman_v1/Sumo_G4_tankman_v1.ino) streams the left distance sensor reading at 9600 baud. The search, edge detection and attack routines are preserved as experiments. The current loop leaves those routines inactive.

| Area | Files and status |
| --- | --- |
| Mechanics | [Selected parts](mechanical/parts.txt), body and track wheel. Some external sensor models are omitted. |
| Electronics | [Arduino Nano board](hardware/mark-4) with three courtyard overlaps flagged in KiCad |
| Testing | [Sensor procedure and limitations](wiki/Sensores.md). No autonomous match result is claimed. |

**Marco Güereca** · [Mark 3 Black Spartan](https://github.com/marcoguereca/Black-Spartan-MiniSumo) · [Mark 8 TITAN](https://github.com/marcoguereca/TITAN-MiniSumo)
