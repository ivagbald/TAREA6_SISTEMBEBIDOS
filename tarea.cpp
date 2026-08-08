#include <Arduino.h>

// Definición de pines
#define EXTERNAL_LED_PIN 4      // Pin asignado para el LED externo
#define BUTTON_PIN GPIO_NUM_33  // Pin del botón para despertar (Debe ser un pin RTC_IO)

// Tiempo de reposo en microsegundos (10 segundos)
#define uS_TO_S_FACTOR 1000000ULL 
#define TIME_TO_SLEEP  10         

// Función para imprimir la razón por la que la ESP32 se despertó
void print_wakeup_reason() {
  esp_sleep_wakeup_cause_t wakeup_reason;
  wakeup_reason = esp_sleep_get_wakeup_cause();

  switch(wakeup_reason) {
    case ESP_SLEEP_WAKEUP_EXT0:     
      Serial.println("Despertó por señal externa usando RTC_IO (Botón presionado)."); 
      break;
    case ESP_SLEEP_WAKEUP_TIMER:    
      Serial.println("Despertó por temporizador."); 
      break;
    default:                        
      Serial.printf("Despertó por otra causa no configurada: %d\n", wakeup_reason); 
      break;
  }
}

// Función que simula la tarea activa del sistema con LED externo
void ejecutar_tarea_activa() {
  Serial.println("Sistema ACTIVO: Iniciando secuencia de parpadeo (10 segundos)...");
  
  // Bucle de 10 iteraciones. Cada ciclo toma 1 segundo (500ms ON + 500ms OFF)
  // 10 iteraciones x 1 segundo = 10 segundos exactos de actividad.
  for (int i = 0; i < 10; i++) {
    digitalWrite(EXTERNAL_LED_PIN, HIGH);
    delay(500);
    digitalWrite(EXTERNAL_LED_PIN, LOW);
    delay(500);
  }
  
  Serial.println("Secuencia finalizada. Preparando para dormir...");
}

void setup() {
  Serial.begin(115200);
  delay(1000); // Dar tiempo al monitor serial para inicializar
  
  // Configurar pines
  pinMode(EXTERNAL_LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLDOWN);

  Serial.println("\n--- INICIO DEL SISTEMA ---");
  
  // 1. Identificar por qué se despertó el microcontrolador
  print_wakeup_reason();

  // 2. Ejecutar la tarea activa (Parpadeo 10s)
  ejecutar_tarea_activa();

  // 3. Configurar los eventos de despertar (Wake-up sources)
  // Despertar por temporizador en 10 segundos
  esp_sleep_enable_timer_wakeup(TIME_TO_SLEEP * uS_TO_S_FACTOR);
  Serial.println("Configurado para despertar por Timer en 10 segundos.");

  // Despertar por pin externo (ext0) esperando un pulso ALTO (1)
  esp_sleep_enable_ext0_wakeup(BUTTON_PIN, 1);
  Serial.println("Configurado para despertar por Pin Externo (Botón en GPIO 33).");

  // Apagar el LED explícitamente antes de dormir (buena práctica para evitar fugas de corriente)
  digitalWrite(EXTERNAL_LED_PIN, LOW);

  // 4. Entrar en modo Deep Sleep
  Serial.println("Entrando en modo Deep Sleep ahora. ¡Buenas noches!");
  Serial.flush(); // Asegurar que los mensajes se envíen antes de dormir
  
  esp_deep_sleep_start();
}

void loop() {
  // El loop queda vacío. La ejecución se reinicia desde el setup() al despertar.
}