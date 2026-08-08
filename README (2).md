# Tarea 6: Sistemas Embebidos - Gestión de Energía (ESP32)

## Descripción del Proyecto
Este repositorio contiene la implementación práctica de modos de ahorro de energía en un microcontrolador ESP32, desarrollado como parte del Ejercicio 1 de la Tarea 6. El proyecto demuestra el uso del modo **Deep Sleep**, alternando entre un estado activo (simulado mediante el parpadeo de un LED externo durante 10 segundos) y un estado de bajo consumo. El sistema puede despertar mediante dos fuentes: un temporizador interno o una interrupción externa a través de un botón.

## Características Principales
* **Modo de Ahorro:** Deep Sleep.
* **Tarea Activa:** Parpadeo de un LED externo conectado al GPIO 4 durante 10 segundos exactos.
* **Fuentes de Despertar (Wake-up Sources):**
  * Temporizador (10 segundos).
  * Pin externo (Botón en GPIO 33 utilizando `ext0`).

## Explicación del Código Paso a Paso

El flujo de ejecución del código es lineal, ya que en el modo Deep Sleep el ESP32 se reinicia por completo cada vez que despierta (el bloque `loop()` queda vacío):

1. **Inicialización (`setup`):** Se configura la comunicación serial a 115200 baudios para la depuración y se definen los modos de los pines (GPIO 4 como salida para el LED, y GPIO 33 como entrada con resistencia Pull-Down interna para el botón).
2. **Identificación de la Causa de Despertar:** Se invoca la función `print_wakeup_reason()`, la cual consulta el registro del ESP32 para determinar si el sistema arrancó por primera vez, si despertó por el temporizador o si fue activado por el botón externo.
3. **Ejecución de la Tarea Activa:** La función `ejecutar_tarea_activa()` inicia un bucle de 10 iteraciones. En cada ciclo, el LED se enciende durante 500 ms y se apaga durante 500 ms, sumando exactamente 10 segundos de actividad.
4. **Configuración de las Fuentes de Despertar:**
   * `esp_sleep_enable_timer_wakeup(...)`: Se configura el RTC para despertar al ESP32 pasados 10 segundos en reposo.
   * `esp_sleep_enable_ext0_wakeup(...)`: Se habilita el GPIO 33 como fuente de interrupción externa, configurado para despertar al detectar un estado ALTO (1).
5. **Entrada en Reposo:** Se apaga el LED explícitamente para evitar fugas de corriente indeseadas y se ejecuta `esp_deep_sleep_start()`. La CPU y los periféricos principales se apagan, reduciendo el consumo drásticamente.

## Instrucciones de Implementación

### 1. Entorno de Desarrollo (PlatformIO)
1. Crea un nuevo proyecto en **Visual Studio Code** utilizando **PlatformIO**, seleccionando una placa ESP32 (ej. `esp32dev`) y el framework **Arduino** o **ESP-IDF** según tu preferencia.
2. Copia el código fuente provisto en el archivo principal (ej. `src/main.cpp`).
3. Compila y sube el código a tu placa ESP32 utilizando la opción *Upload*.

### 2. Conexiones Físicas (Hardware Real)
* **LED Externo:** Conecta el ánodo del LED al **GPIO 4**, y el cátodo a una resistencia limitadora (ej. 330Ω) conectada a **GND**.
* **Botón de Despertar:** Conecta un extremo del botón a **3V3** y el otro extremo al **GPIO 33**.

### 3. Simulación en Wokwi
Si deseas validar la lógica mediante simulación antes de pasar al hardware físico:
1. Abre un nuevo proyecto ESP32 en [Wokwi](https://wokwi.com/).
2. Pega el código fuente en el editor de código.
3. Reemplaza el contenido de la pestaña `diagram.json` con el código JSON del esquema, el cual generará automáticamente la placa, el LED, la resistencia y el botón con sus respectivas conexiones.
4. Inicia la simulación para visualizar el comportamiento en el monitor serial y en el circuito interactivo.
