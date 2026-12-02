# Sistemas-Empotrados-Final-Proyect
🎮 Controlador RGB para Setup Gamer (ESP32-S3 + ESP-IDF)Proyecto final de la asignatura Sistemas Empotrados (Escuela Politécnica Superior).Sistema empotrado autónomo de iluminación ambiental RGB pensado para un setup gamer, que permite recorrer todo el espectro cromático ($0^\circ\text{–}360^\circ$) de forma fluida y sin parpadeo mediante un único potenciómetro físico.🎯 Motivación y funcionamientoEn lugar de depender de software pesado en segundo plano para cambiar las luces del escritorio, este proyecto implementa un controlador hardware económico y de respuesta instantánea:Captación (ADC1): Lee la tensión analógica del potenciómetro en el GPIO 4 (ADC1_CHANNEL_3) con resolución de 12 bits ($0\text{–}4095$) usando el driver adc_oneshot y su handle (adc1_handle).Procesado local (HSV → RGB): Mapea la lectura cruda a un ángulo de tono Hue ($0^\circ\text{–}360^\circ$) y calcula localmente los valores R, G y B ($0\text{–}255$) con saturación y brillo máximos.Actuación (PWM LEDC): Modula el brillo de cada color del LED RGB a 5 kHz (resolución de 8 bits) mediante el periférico hardware LEDC, evitando cualquier parpadeo visible o banding en cámara.Temporización no bloqueante: El bucle principal en app_main() se actualiza a 50 Hz usando vTaskDelay(pdMS_TO_TICKS(20)) sobre FreeRTOS.🧩 Diagrama de bloques+-----------------------+    GPIO 4 (0-3.3V)    +-------------------------------------------+
|   ENTRADA (SENSOR)    | --------------------> |     PROCESADO LOCAL (ESP32-S3-WROOM-1)    |
|                       |                       |                                           |
|  Potenciómetro lineal |                       |  [1] ADC1 Oneshot (adc1_handle, 12 bits)  |
|  (3V3, SIG, GND)      |                       |                     |                     |
+-----------------------+                       |                     v                     |
                                                |  [2] Conversión HSV -> RGB (0°-360°)      |
                                                |                     |                     |
                                                |                     v                     |
                                                |  [3] PWM Hardware LEDC (5 kHz, 8 bits)    |
                                                |      + FreeRTOS vTaskDelay(20 ms / 50 Hz) |
                                                +---------------------+---------------------+
                                                                      |
                                                       PWM: GPIO 12 (R), 13 (G), 14 (B)
                                                                      v
                                                +-------------------------------------------+
                                                |            SALIDA (ACTUADOR)              |
                                                |                                           |
                                                |  3x Resistencias 220 Ω + LED RGB (Cátodo) |
                                                +-------------------------------------------+
🔌 Hardware y conexiones (Pinout)Componentes necesarios1x Placa ESP32-S3-WROOM-1 (ESP32-S3-DevKitC-1)1x Potenciómetro lineal (10 kΩ)1x LED RGB de Cátodo Común (Common Cathode)3x Resistencias de 220 Ω (limitación de corriente por canal)Tabla de conexionesComponentePin del componentePin en ESP32-S3FunciónPotenciómetroVCC3V3Alimentación positiva (3,3 V)PotenciómetroSIG (central)GPIO 4Entrada analógica ADC1_CHANNEL_3PotenciómetroGNDGNDMasa comúnLED RGBR (Rojo)GPIO 12 (vía 220 Ω)Salida PWM LEDC_CHANNEL_0LED RGBG (Verde)GPIO 13 (vía 220 Ω)Salida PWM LEDC_CHANNEL_1LED RGBB (Azul)GPIO 14 (vía 220 Ω)Salida PWM LEDC_CHANNEL_2LED RGBCOMGNDCátodo común a tierraNota: Si utilizas un LED RGB de ánodo común, conecta COM a 3V3 e invierte los valores en set_rgb_color() (255 - r, 255 - g, 255 - b).📚 Librerías y dependenciasLibrería / ComponenteVersiónOrigenUsoESP-IDFv5.2.x / v5.3.xespressif/esp-idfFramework oficial en C para ESP32-S3esp_adc (esp_adc/adc_oneshot.h)Integrada en ESP-IDF v5.xComponente oficial EspressifLectura ADC1 mediante adc1_handle (12 bits, 12 dB)driver/ledc (driver/ledc.h)Integrada en ESP-IDF v5.xComponente oficial EspressifGeneración PWM hardware a 5 kHz (Timer 0 + 3 canales)FreeRTOS (freertos/task.h)v10.5.1 (SMP ESP-IDF)freertos.orgTemporización no bloqueante (vTaskDelay)Newlib (stdio.h, math.h)v4.3.0 (xtensa-esp-elf)sourceware.org/newlibFunciones matemáticas (fabsf, fmodf) para HSV→RGB📁 Estructura del proyecto.
├── main/
│   ├── CMakeLists.txt
│   └── main.c              # Código fuente principal (ADC, HSV->RGB, PWM LEDC)
├── docs/
│   ├── circuito_wokwi.png  # Esquema del circuito en Wokwi
│   └── memoria.pdf         # Memoria completa del proyecto
├── diagram.json            # Esquema de conexiones para Wokwi
├── CMakeLists.txt          # Configuración raíz de ESP-IDF
└── README.md               # Este archivo
🚀 Cómo ejecutar el proyectoOpción 1: Simulación rápida en WokwiAbre un nuevo proyecto ESP-IDF (ESP32-S3) en Wokwi.Copia el contenido de main/main.c en el editor de código.Monta el circuito siguiendo la tabla de conexiones (o pega el archivo diagram.json).Pulsa Play y gira el potenciómetro para ver la transición continua por todo el arcoíris.Opción 2: Compilación y flasheo local (VS Code + ESP-IDF)Asegúrate de tener instalado ESP-IDF v5.x y el entorno cargado:# 1. Clonar el repositorio
git clone https://github.com/TU_USUARIO/TU_REPOSITORIO.git
cd TU_REPOSITORIO

# 2. Seleccionar el objetivo ESP32-S3
idf.py set-target esp32s3

# 3. Compilar el proyecto
idf.py build

# 4. Flashear en la placa y abrir el monitor serie
idf.py -p COMx flash monitor
(Sustituye COMx por tu puerto serie, por ejemplo COM3 en Windows o /dev/ttyUSB0 en Linux).🌈 Modos de uso en el Setup GamerRango del potenciómetroÁngulo HueColor resultanteUso recomendado0 % – 17 %$0^\circ\text{–}60^\circ$Rojo → Naranja → AmarilloBias lighting nocturno para reducir fatiga visual33 %$120^\circ$Verde neónEstética gamer / fondo de streaming50 % – 67 %$180^\circ\text{–}240^\circ$Cian → Azul profundoModo concentración / estudio83 %$300^\circ$Magenta / VioletaAmbiente cyberpunk / partidas nocturnas🔮 Trabajo futuro[ ] Añadir etapa de potencia con MOSFETs o migrar a tiras direccionables WS2812B (usando el periférico RMT).[ ] Incorporar un segundo potenciómetro para controlar el brillo ($V$) y un pulsador con ISR para cambiar entre efectos.[ ] Añadir filtro de media móvil (EMA) para eliminar ruido del ADC en montaje físico.[ ] Exponer control remoto vía Wi-Fi / MQTT (aprovechando que ADC1 es 100 % compatible con Wi-Fi).👥 Autores[Tu Nombre y Apellidos] — Desarrollo de firmware, diseño del circuito y documentación.[Nombre del compañero/a] (opcional)Proyecto académico desarrollado para la asignatura de Sistemas Empotrados.
