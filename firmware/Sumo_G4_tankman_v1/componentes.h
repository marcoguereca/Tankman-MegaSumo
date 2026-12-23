class GP2Y0A21 {
  private:
    int pin;
    const float voltageConversion = 0.0048828125; // 5V/1024
    float MaxD;
    float MinD;

  public:
    GP2Y0A21(int analogPin,float max, float min) {
      pin = analogPin;
      MaxD=max;
      MinD=min;

    }

    float getDistance() {
      // Tomar múltiples muestras para estabilizar la lectura
      int sum = 0;
      for(int i = 0; i < 5; i++) {
        sum += analogRead(pin);
        delay(10);
      }
      int sensorValue = sum / 5;

      // Convertir lectura analógica a voltaje
      float voltage = sensorValue * voltageConversion;

      // Convertir voltaje a distancia en cm usando la curva característica del sensor
      // La fórmula es una aproximación basada en la hoja de datos
      float distance = 27.86 * pow(voltage, -1.15);

      // Limitar el rango según especificaciones (10-80cm)
      if(distance > MaxD) distance = MaxD;
      if(distance < MinD) distance = MinD;
     

      return distance;
    }

    int getRawValue() {
      return analogRead(pin);
    }
};

class L298N {
  private:
    // Pines de control
    int IN1 ;      
    int IN2 ;         
    int IN3 ;      
    int IN4 ;      
      
    
  public:
    // Constructor
    L298N(int pin_in1, int pin_in2, int pin_in3, int pin_in4) {
      IN1 = pin_in1;
      IN2 = pin_in2;
      IN3 = pin_in3;
      IN4 = pin_in4;
      
      // Configurar pines como salida
      pinMode(IN1, OUTPUT);    
      pinMode(IN2, OUTPUT);   
      pinMode(IN3, OUTPUT);   
      pinMode(IN4, OUTPUT);   
      
      // Inicialmente detenido
     // detener();
    }
     void avanzar() {
      digitalWrite(IN1, LOW);
      digitalWrite(IN2, HIGH);

      digitalWrite(IN3, LOW);
      digitalWrite(IN4, HIGH);
    }
    // Método para retroceder
    void retroceder() {
      digitalWrite(IN1, HIGH);
      digitalWrite(IN2, LOW);

      digitalWrite(IN3, HIGH);
      digitalWrite(IN4, LOW);
    }

    // Método para girar a la derecha
    void derecha() {
      digitalWrite(IN1, HIGH);
      digitalWrite(IN2, LOW);
      digitalWrite(IN3, LOW);
      digitalWrite(IN4, HIGH);
    }

    // Método para girar a la izquierda
    void izquierda() {
      digitalWrite(IN1, LOW);
      digitalWrite(IN2, HIGH);
      digitalWrite(IN3, HIGH);
      digitalWrite(IN4, LOW);
    }

    // Método para detener
    void detener() {
      digitalWrite(IN1, LOW);
      digitalWrite(IN2, LOW);
      digitalWrite(IN3, LOW);
      digitalWrite(IN4, LOW);
    }
    void prueba(){
      avanzar();
      delay(2000);
      derecha();
      delay(615);
}
 
};
class TCRT5000 {
  private:
    int sensorPin;           // Pin digital para el sensor
    bool ultimoEstado;       // Último estado leído
    unsigned long ultimaLectura;  // Tiempo de la última lectura
    const int TIEMPO_DEBOUNCE = 20; // Tiempo mínimo entre lecturas (ms)
    
    // Variables para diagnóstico
    unsigned long contadorLecturas;
    unsigned long cambiosDetectados;
    bool debugActivo;

  public:
    // Constructor
    TCRT5000(int pinSensor) {
      sensorPin = pinSensor;
      pinMode(sensorPin, INPUT);
      ultimaLectura = 0;
      contadorLecturas = 0;
      cambiosDetectados = 0;
      debugActivo = false;
    }

    // Activar modo debug
    void iniciarDebug(long velocidadSerial = 9600) {
      Serial.begin(velocidadSerial);
      debugActivo = true;
      Serial.println("Debug TCRT5000 iniciado");
      Serial.println("Calibrando sensor...");
      calibrar();
    }

    // Calibración inicial
    void calibrar() {
      Serial.println("Coloca el sensor sobre superficie NEGRA");
      delay(5000);
      bool valorNegro = digitalRead(sensorPin);
      Serial.print("Valor leído en NEGRO: ");
      Serial.println(valorNegro);
      
      Serial.println("Coloca el sensor sobre superficie BLANCA");
      delay(5000);
      bool valorBlanco = digitalRead(sensorPin);
      Serial.print("Valor leído en BLANCO: ");
      Serial.println(valorBlanco);
      
      if(valorNegro == valorBlanco) {
        Serial.println("ERROR: No se detecta diferencia entre superficies!");
        Serial.println("Posibles problemas:");
        Serial.println("1. Distancia incorrecta al suelo");
        Serial.println("2. Superficie muy reflectante");
        Serial.println("3. Problema en conexión del sensor");
      } else {
        Serial.println("Calibración exitosa!");
      }
    }

    // Leer estado actual del sensor con debouncing y diagnóstico
    bool leerEstado() {
      contadorLecturas++;
      
      if (millis() - ultimaLectura < TIEMPO_DEBOUNCE) {
        return ultimoEstado;
      }

      bool estadoActual = digitalRead(sensorPin);
      
      // Detectar cambios para diagnóstico
      if(estadoActual != ultimoEstado) {
        cambiosDetectados++;
        if(debugActivo) {
          Serial.print("Cambio detectado: ");
          Serial.print(ultimoEstado ? "BLANCO" : "NEGRO");
          Serial.print(" -> ");
          Serial.println(estadoActual ? "BLANCO" : "NEGRO");
        }
      }
      
      ultimaLectura = millis();
      ultimoEstado = estadoActual;
      return estadoActual;
    }

    // Detectar si llegó al borde blanco
    bool detectarBorde() {
      return leerEstado() == LOW;  //superficie blanca
    }

    // Detectar si está sobre superficie negra
    bool estaEnNegro() {
      return leerEstado() == HIGH;   // superficie negra
    }
};
