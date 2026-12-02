// Autor: Luis Miguel Ramírez de los Santos - Matrícula 20250139
// Materia: IA e IoT - ITLA
// Ejemplo 3: Comunicación entre tareas con cola y mutex

#include <Arduino.h>

QueueHandle_t colaDatos;
SemaphoreHandle_t mutexSerial;

struct Lectura {
  float temp;
  float hum;
};

// Productor: simula la lectura del sensor
void tareaSensor(void *pv) {
  Lectura l;
  for (;;) {
    l.temp = 25.0 + random(0, 100) / 10.0;
    l.hum  = 50.0 + random(0, 300) / 10.0;
    xQueueSend(colaDatos, &l, portMAX_DELAY);
    vTaskDelay(pdMS_TO_TICKS(2000));
  }
}

// Consumidor: procesa el dato y genera la alerta
void tareaAlerta(void *pv) {
  Lectura l;
  for (;;) {
    if (xQueueReceive(colaDatos, &l, portMAX_DELAY) == pdTRUE) {
      xSemaphoreTake(mutexSerial, portMAX_DELAY);
      Serial.printf("T=%.1f C  H=%.1f %%\n", l.temp, l.hum);
      if (l.temp > 30.0) {
        Serial.println("ALERTA: temperatura alta");
      }
      xSemaphoreGive(mutexSerial);
    }
  }
}

void setup() {
  Serial.begin(115200);
  colaDatos   = xQueueCreate(10, sizeof(Lectura));
  mutexSerial = xSemaphoreCreateMutex();
  xTaskCreatePinnedToCore(tareaSensor, "Sensor", 4096, NULL, 2, NULL, 1);
  xTaskCreatePinnedToCore(tareaAlerta, "Alerta", 4096, NULL, 1, NULL, 1);
}

void loop() {
  vTaskDelete(NULL);
}
