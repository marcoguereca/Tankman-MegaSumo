# Qué mide el programa

El [sketch de Tankman](../firmware/Sumo_G4_tankman_v1/Sumo_G4_tankman_v1.ino) declara un sensor izquierdo en A1 y otro derecho en A0. El bucle activo solo imprime `SensorI.getDistance()`. El bloque que procesaba el interruptor y el modo de exhibición está comentado.

![Lectura de distancia](images/arquitectura.svg)

*La rama inferior describe las funciones presentes en el código que quedan fuera del bucle activo.*

[Ver loop() y el bloque comentado](../firmware/Sumo_G4_tankman_v1/Sumo_G4_tankman_v1.ino#L52)

La [clase GP2Y0A21](../firmware/Sumo_G4_tankman_v1/componentes.h) promedia cinco lecturas. Supone una conversión de 5 V entre 1024 niveles y estima la distancia mediante `27.86 × V^(-1.15)`. El resultado se limita al intervalo de 6 a 80 cm. Los extremos indican saturación posible.

## Prueba propuesta

Mantén desconectada la potencia de motores. Tras verificar placa, alimentación y pines, abre el monitor serie a 9600 baudios. Coloca un objeto a distancias conocidas y registra varias muestras en cada posición. Contrasta el valor mediano con una regla.

La función de presencia descarta valores mayores de 15 y hasta 21 cm. Ese filtro pertenece a la lógica experimental y no se aplica a la salida serie actual. Las funciones de búsqueda y ataque tampoco están activas. Falta validar el ciclo autónomo completo.

[Índice](Home.md)
