# Tankman · Mark 4

Tankman es un mega sumo. En esta rama de la serie se exploró la tracción por orugas y el uso de sensores para localizar al rival.

![Cuerpo de Tankman con la rueda de oruga a su lado](images/cad.jpg)

*Render de los STL de Tankman. La rueda se presenta separada para mostrar su perfil. El color rojo distingue la pieza móvil.*

## Mecánica

Abre `Sumo_tankman_assembled.SLDASM` desde el [archivo de SolidWorks](../mechanical/Tankman-4-SolidWorks.zip). Conserva las subcarpetas para mantener las referencias. El paquete contiene una selección de piezas y excluye algunos modelos externos de sensores. El ensamble puede solicitar referencias adicionales.

- [Chasis](../mechanical/stl/Sumo_tankman.STL) para evaluar el espacio de los motores.
- [Rueda de oruga](../mechanical/stl/Track_Wheel.STL) para estudiar la interfaz de transmisión.
- [Perfil DXF](../mechanical/Armadura_sumo_tankman.DXF) para comparar la armadura con el cuerpo.

Se deben revisar la alineación de las ruedas, la tensión de la oruga y la holgura con la armadura antes de fabricar. La vista guardada no demuestra movimiento ni ajuste.

| Ensamble guardado en SolidWorks | Armadura del chasis |
| --- | --- |
| ![Ensamble guardado en SolidWorks](images/tankman.png) | ![Armadura del chasis](images/armor.png) |

## Electrónica

El [proyecto KiCad](../hardware/mark-4) incluye una huella de Arduino Nano y una interfaz para L298N. Al recalcular zonas en KiCad 10.0.7, el DRC no señaló conexiones pendientes. Sí registró tres solapes de área entre A1 y R1, R2 y R3. El ERC reportó 21 errores. Examina el [reporte](../hardware/mark-4/checks.csv) y la correspondencia de pines antes de usar el circuito.

## Placa y esquemático · Tankman

| Cara superior | Cara inferior |
| --- | --- |
| ![Cara superior](images/mark4-top.png) | ![Cara inferior](images/mark4-bottom.png) |

*Vistas de KiCad. Las huellas sin modelo 3D aparecen vacías.*

La placa identifica tres conectores HC-SR y dos entradas QRE. En el sketch, A1 y A0 corresponden a sensores GP2Y0A21. El pin 7 se usa como interruptor, mientras que en la placa corresponde a Trig3. Antes de conectar sensores, confirma cuál de las dos configuraciones utiliza el prototipo.

![Esquema eléctrico de Tankman](images/mark4-schematic.png)

[Esquema completo en PDF](images/mark4-schematic.pdf) · [Trazado de cobre en SVG](images/mark4-copper.svg)

![Capas de cobre de Tankman](images/mark4-copper.svg)

*Vista desde arriba. Rojo para F.Cu, azul para B.Cu y violeta para los pads compartidos. Las capas se superponen.*

[Lectura de sensores](Sensores.md) · [Volver al proyecto](../README.md)
