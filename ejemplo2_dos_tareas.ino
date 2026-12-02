// Autor: Luis Miguel Ramírez de los Santos - Matrícula 20250139
// Materia: IA e IoT - ITLA
// Ejemplo 2: Dos tareas en núcleos distintos (paralelismo real)

void tareaA(void *pv) {
  for (;;) {
    Serial.printf("Tarea A en nucleo %d\n", xPortGetCoreID());
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}

void tareaB(void *pv) {
  for (;;) {
    Serial.printf("Tarea B en nucleo %d\n", xPortGetCoreID());
    vTaskDelay(pdMS_TO_TICKS(1500));
  }
}

void setup() {
  Serial.begin(115200);
  xTaskCreatePinnedToCore(tareaA, "TareaA", 2048, NULL, 1, NULL, 0);
  xTaskCreatePinnedToCore(tareaB, "TareaB", 2048, NULL, 1, NULL, 1);
}

void loop() {
  vTaskDelete(NULL);
}
