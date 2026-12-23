#include "componentes.h"  // Archivo para guardar datos

// Constantes de configuración
const float MaxD = 80;           // Valor máximo de distancia en cm
const float MinD = 6;            // Valor mínimo de distancia en cm

const float rangoNuloMin = 15;   // Mínimo rango de error del sensor
const float rangoNuloMax = 21;   // Máximo rango de error del sensor
int contadorSW = 0;              // Contador para activación del modo de ataque

// Constantes para tiempos (en milisegundos)
const unsigned long TIEMPO_ATAQUE_FRENTE = 1500;    
const unsigned long TIEMPO_GIRO = 300;              
const unsigned long TIEMPO_AVANCE = 1000;           
const unsigned long TIEMPO_GIRO_BUSQUEDA = 400;     

// Estados para movimientos
const int INICIO = 0;
const int GIRANDO = 1;
const int AVANZANDO = 2;
const int SEGUNDO_GIRO = 3;

// Variables globales para control de tiempo
unsigned long tiempoAnteriorAtaque = 0;
unsigned long tiempoInicioMovimiento = 0;
bool ataqueEnProgreso = false;
int estadoAtaque = INICIO;

#define Rival_E 1
#define Rival_D 2
#define Rival_I 3
#define NoRival 4
#define sw 7

// Variables globales para el seguimiento de posiciones
int ultimasPosiciones[3];    // Almacena las últimas 3 posiciones
int contadorLecturas = 0;    // Cuenta las lecturas realizadas
int posicionConfirmada = 0;  // Posición después de 3 lecturas iguales
const float tolerancia = 5;  // Tolerancia para comparación de distancias

// Objetos de sensores y motores
GP2Y0A21 SensorI(A1, MaxD, MinD);
GP2Y0A21 SensorD(A0, MaxD, MinD);
L298N motores(12, 11, 9, 8);
TCRT5000 LineS(5);

void setup() {
  Serial.begin(9600);  // Inicializar la comunicación serial
  pinMode(sw, INPUT);
}

void loop() {
 /* int estadoBoton = digitalRead(sw);
  if (estadoBoton == LOW) {
    contadorSW++;
  }

  // Verificar si se detecta línea y ejecutar evasión si es necesario
  

  switch (estadoBoton) {
    case LOW:
      //InsideDoyo();
      //Mapeo();
      if (contadorSW == 1) {
        Serial.println("Preparando ataque");
        delay(2000);  // Pausa de 5 segundos antes de comenzar ataque
      }
      modo_exibicion();
      //Ataque(posicionConfirmada);
      //medir_test();
      break;

    case HIGH:
      contadorSW = 0;
      motores.detener();
      Serial.println("Motor detenido");
      delay(50);
      break;
  }*/
  Serial.println(SensorI.getDistance());
}

// Verificar si hay presencia en función de la distancia medida
bool Prescencia(float distancia) {
  if (distancia > rangoNuloMin && distancia <= rangoNuloMax) {
    return false;  // No hay presencia detectada
  }
  return (distancia >= MinD && distancia <= MaxD);
}

// Verificar si las últimas 3 posiciones son iguales
bool posicionesConsistentes() {
  if (contadorLecturas < 3) return false;
  return (ultimasPosiciones[0] == ultimasPosiciones[1] &&
          ultimasPosiciones[1] == ultimasPosiciones[2]);
}

// Reiniciar el sistema de detección
void reiniciarMapeo() {
  contadorLecturas = 0;
  posicionConfirmada = NoRival;
  for (int i = 0; i < 3; i++) {
    ultimasPosiciones[i] = NoRival;
  }
}

// Mapeo para determinar la posición del oponente
void Mapeo() {
  // Obtener distancias de los sensores
  float distanciaI = SensorI.getDistance();
  float distanciaD = SensorD.getDistance();

  // Determinar la presencia del oponente
  bool SectorI = Prescencia(distanciaI);
  bool SectorD = Prescencia(distanciaD);

  // Identificar la posición del oponente
  int posicionActual;
  if (SectorI && SectorD) {
    if (abs(distanciaI - distanciaD) <= tolerancia && distanciaD < 70) {
      posicionActual = Rival_E;
    } else if (distanciaI < distanciaD) {
      posicionActual = Rival_I;
    } else {
      posicionActual = Rival_D;
    }
  } else {
    posicionActual = NoRival;
  }

  // Actualizar el array de últimas posiciones
  ultimasPosiciones[contadorLecturas % 3] = posicionActual;
  contadorLecturas++;

  // Confirmar la posición si hay 3 lecturas iguales consecutivas
  if (posicionesConsistentes()) {
    posicionConfirmada = ultimasPosiciones[0];
  }

  delay(50);  // Pausa para evitar sobrecarga
}

// Verificar si el robot está en el borde del área (línea detectada)
void InsideDoyo() {
  if (LineS.detectarBorde()) {
    Serial.println("¡Línea detectada! Evadiendo...");
    ataqueEnProgreso = false;
    estadoAtaque = INICIO;
    // Maniobra de evasión
    motores.retroceder();
    delay(400);  // Tiempo de retroceso para evitar la línea
    motores.derecha();
    delay(400);
  }
}

// Función de ataque en función de la posición del oponente utilizando millis()
void Ataque(int x) {
  unsigned long tiempoActual = millis();

  if (!ataqueEnProgreso) {
    ataqueEnProgreso = true;
    tiempoInicioMovimiento = tiempoActual;

    if (x == Rival_E) {  // Rival al frente
      motores.avanzar();
      Serial.println("Atacando al frente");
    } else if (x == Rival_I) {  // Rival a la izquierda
      motores.avanzar();
      Serial.println("Rival a la izquierda. Avanzando y girando.");
    } else if (x == Rival_D) {  // Rival a la derecha
      motores.avanzar();
      Serial.println("Rival a la derecha. Avanzando y girando.");
    } else {  // NoRival, girar sobre su eje para buscar
      motores.izquierda();
      Serial.println("Buscando rival...");
    }
  }

  // Control de tiempos de movimiento
  if (x == Rival_E && tiempoActual - tiempoInicioMovimiento >= TIEMPO_ATAQUE_FRENTE) {
    ataqueEnProgreso = false;  // Finaliza el ataque frontal
  } else if (x == Rival_I && tiempoActual - tiempoInicioMovimiento >= TIEMPO_AVANCE) {
    motores.izquierda();  // Gira a la izquierda después de avanzar
    if (tiempoActual - tiempoInicioMovimiento >= TIEMPO_AVANCE + TIEMPO_GIRO) {
      ataqueEnProgreso = false;  // Termina el giro a la izquierda
    }
  } else if (x == Rival_D && tiempoActual - tiempoInicioMovimiento >= TIEMPO_AVANCE) {
    motores.derecha();  // Gira a la derecha después de avanzar
    if (tiempoActual - tiempoInicioMovimiento >= TIEMPO_AVANCE + TIEMPO_GIRO) {
      ataqueEnProgreso = false;  // Termina el giro a la derecha
    }
  } else if (x == NoRival && tiempoActual - tiempoInicioMovimiento >= TIEMPO_GIRO_BUSQUEDA) {
    ataqueEnProgreso = false;  // Finaliza el giro de búsqueda
  }
}

void medir_test() {
  float distanciaI = SensorI.getDistance();
  float distanciaD = SensorD.getDistance();
  Serial.print("Distancia I: ");
  Serial.print(distanciaI);
  Serial.print(" cm, Distancia D: ");
  Serial.println(distanciaD);
}

void sw_test() {
  Serial.println(digitalRead(sw));
}

void modo_exibicion(){
  motores.avanzar();
  delay(1000);
  motores.derecha();
  delay(300);
   motores.izquierda();
  delay(400);
  motores.derecha();
  delay(500);
  motores.retroceder();
  delay(500);
  
}