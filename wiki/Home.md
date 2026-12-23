# Tankman · Mark 4

Tankman es un mega sumo. En esta rama de la serie se exploró la tracción por orugas y el uso de sensores para localizar al rival.

## Mecánica

Abre `Sumo_tankman_assembled.SLDASM` desde el [archivo de SolidWorks](../mechanical/Tankman-4-SolidWorks.zip). Conserva las subcarpetas para mantener las referencias. El paquete contiene una selección de piezas y excluye algunos modelos externos de sensores. El ensamble puede solicitar referencias adicionales.

- [Chasis](../mechanical/stl/Sumo_tankman.STL) para evaluar el espacio de los motores.
- [Rueda de oruga](../mechanical/stl/Track_Wheel.STL) para estudiar la interfaz de transmisión.
- [Perfil DXF](../mechanical/Armadura_sumo_tankman.DXF) para comparar la armadura con el cuerpo.

Se deben revisar la alineación de las ruedas, la tensión de la oruga y la holgura con la armadura antes de fabricar. La vista guardada no demuestra movimiento ni ajuste.

## Electrónica

El [proyecto KiCad](../hardware/mark-4) incluye una huella de Arduino Nano y una interfaz para L298N. Al recalcular zonas en KiCad 10.0.7, el DRC no señaló conexiones pendientes. Sí registró tres solapes de área entre A1 y R1, R2 y R3. El ERC reportó 21 errores. Examina el [reporte](../hardware/mark-4/checks.csv) y la correspondencia de pines antes de usar el circuito.

[Lectura de sensores](Sensores.md) · [Volver al proyecto](../README.md)
