// Autor: Luis Miguel Ramírez de los Santos - Matrícula 20250139
// Materia: IA e IoT - ITLA
// Ejemplo 1: Multitarea cooperativa con millis()

const int LED = 13;
unsigned long tLed = 0, tMsg = 0;
bool estadoLed = false;

void setup() {
  pinMode(LED, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  unsigned long ahora = millis();

  // Actividad 1: parpadeo del LED cada 500 ms
  if (ahora - tLed >= 500) {
    tLed = ahora;
    estadoLed = !estadoLed;
    digitalWrite(LED, estadoLed);
  }

  // Actividad 2: mensaje cada 2 segundos
  if (ahora - tMsg >= 2000) {
    tMsg = ahora;
    Serial.println("Actividad 2 ejecutada");
  }
}
