<div align="center">

# 🫀 Tranqui
### Centro de Monitoreo Biosensorial y Retroalimentación Háptica en Tiempo Real para ESP32-S3

![ESP32-S3](https://img.shields.io/badge/ESP32--S3-000000?style=for-the-badge&logo=espressif&logoColor=white)
![C++11](https://img.shields.io/badge/C%2B%2B11-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![FreeRTOS](https://img.shields.io/badge/FreeRTOS-2%20Núcleos-1E88E5?style=for-the-badge)
![Arduino IDE](https://img.shields.io/badge/Arduino%20IDE-00979D?style=for-the-badge&logo=arduino&logoColor=white)
![Estado](https://img.shields.io/badge/Estado-Prototipo%20Funcional-success?style=for-the-badge)

</div>

---

## 📋 Sobre el Proyecto

**Tranqui** es un prototipo de sistema embebido portátil y táctil basado en **ESP32-S3**, orientado al monitoreo biosensorial en tiempo real para apoyar el manejo de episodios de ansiedad, estrés o tensión física.

El dispositivo adquiere simultáneamente señales cardiovasculares mediante fotopletismografía (**MAX30102**) y fuerza de agarre mediante un sensor resistivo (**FSR 402**). A partir de estas lecturas, procesa métricas fisiológicas en el propio microcontrolador, activa retroalimentación física mediante motor de vibración y buzzer y transmite la telemetría junto con la onda de pulso en vivo hacia un dashboard web local vía WiFi.

> **Nota de alcance:** Es un prototipo académico/educativo. Los umbrales fisiológicos y de fuerza no están validados clínicamente y no sustituyen equipos médicos certificados.

---

## ✨ Características Implementadas

### 💓 Procesamiento de Señal PPG (`MAX30102`)
* **Muestreo estable a 100 Hz efectivos:** Lectura de FIFO por I2C (400 sps con promedio interno de 4) y estimación periódica de la frecuencia de muestreo real para compensar tolerancias del reloj interno.
* **Filtrado digital en cascada (4.º orden):** Dos filtros IIR `Biquad` (pasa-altos a `0.5 Hz` + pasa-bajos a `5 Hz`) que eliminan la deriva DC y el ruido de alta frecuencia.
* **Detección de latidos y métricas:** Refinamiento de picos por interpolación parabólica, rechazo de intervalos atípicos por mediana y cálculo en tiempo real de **BPM**, **SpO₂**, **HRV** (**RMSSD** y **SDNN**), **índice de perfusión (PI)** y **calidad de señal (0–100)**.
* **Control automático de corriente de los emisores ópticos rojo e infrarrojo del MAX30102 (AGC) y recuperación:** detección de dedo con histéresis y reconexión automática si el sensor deja de responder. Estos emisores forman parte del sensor óptico; no son indicadores externos de estado.

### ✊ Medición de Fuerza y Actuadores (`FSR 402`)
* **Adquisición a 200 Hz:** Sobremuestreo x16 (`analogReadMilliVolts` en ADC de 12 bits) con filtro exponencial y conversión de voltaje a conductancia ($\mu\text{S}$) e interpolación lineal a Newtons mediante tabla calibrable.
* **Alertas hápticas y sonoras con histéresis:** Activación inmediata del motor de vibración y buzzer activo al superar el umbral configurable (`2.0 N` por defecto), con antirrebote e histéresis de apagado al 85 %.

### 🌬️ Guía respiratoria 4-4-8 y Arquitectura Dual-Core
* **Aislamiento de adquisición (Core 1):** La tarea prioritaria (`5 ms`, `vTaskDelayUntil`) atiende FSR, sensores y temporización respiratoria sin bloquear la lectura del MAX30102.
* **Servidor Web Asíncrono (Core 0):** La tarea web (`prioridad 2`, cada `100 ms`) sirve el dashboard desde Flash (`PROGMEM`) y transmite telemetría JSON mediante **Server-Sent Events** (`/events` y `/api`).
* **Sincronización segura:** Intercambio de telemetría y búfer circular de onda (64 muestras) entre núcleos mediante secciones críticas (`portMUX_TYPE`).

| Fase | Duración | Señal del buzzer | Instrucción |
| :--- | :---: | :--- | :--- |
| **Inhalar** | 4 s | Aviso breve al comenzar | Inspirar suavemente |
| **Sostener** | 4 s | Aviso breve al comenzar | Mantener sin forzar |
| **Exhalar** | 8 s | Aviso breve al comenzar | Soltar el aire lentamente |

El ejercicio se inicia y detiene manualmente desde el dashboard. El ciclo se repite hasta detenerlo; el buzzer emite un pulso de aproximadamente `120 ms` al comienzo de cada fase. La temporización corre en Core 1 mediante una máquina de estados no bloqueante y no introduce retardos deliberados en la adquisición del oxímetro.

---

## 🛠️ Hardware y Conexiones

### Componentes utilizados
* **Microcontrolador:** ESP32-S3
* **Sensor biométrico:** MAX30102 / MAX30105 (fotopletismografía rojo + IR)
* **Sensor de fuerza:** FSR 402 en divisor de voltaje con resistencia fija de `10 kΩ`
* **Actuadores:** Motor de vibración (con transistor NPN/MOSFET y diodo de rueda libre) y buzzer activo

### Asignación de pines

| Función | Pin ESP32-S3 | Notas |
| :--- | :--- | :--- |
| I2C SDA / SCL (`MAX30102`) | `GPIO 8` / `GPIO 9` | Bus I2C rápido |
| Sensor de fuerza (`FSR 402`) | `GPIO 4` | Entrada analógica `ADC1` (compatible con WiFi) |
| Motor de vibración | `GPIO 6` | Salida digital hacia etapa de potencia |
| Buzzer activo | `GPIO 7` | Nivel alto (`HIGH`) |

---

## 📂 Estructura del Proyecto

El firmware está organizado de forma modular bajo `src/` para separar la calibración física, los algoritmos matemáticos puros, los controladores de hardware y la capa de red:

```text
📦 Tranqui
├── 📄 Tranqui.ino                    # Punto de entrada para Arduino IDE (setup / loop)
├── 📄 .gitignore                     # Exclusiones de compilación y entorno
├── 📄 README.md                      # Documentación principal del proyecto
│
└── 📁 src/
    ├── 📁 app/                       # Orquestación y tareas FreeRTOS (Core 0 / Core 1)
    │   ├── sistema.h
    │   └── sistema.cpp
    │
    ├── 📁 config/                    # Configuración de hardware y calibración centralizada
    │   ├── hardware_config.h         # Pines, credenciales WiFi AP y periodos
    │   └── calibracion.h             # Tabla FSR, curva SpO2, AGC y umbrales clínicos
    │
    ├── 📁 domain/                    # Lógica matemática pura (sin dependencias de hardware)
    │   ├── telemetria.h              # Estructuras compartidas y códigos de estado
    │   ├── biquad.h / .cpp           # Filtro digital IIR de 2.º orden
    │   ├── fuerza_math.h / .cpp      # Interpolación conductancia (uS) -> Newtons
    │   └── ppg.h / .cpp              # Detección de latidos, BPM, RMSSD, SDNN y SpO2
    │
    ├── 📁 sync/                      # Canal seguro entre núcleos (portMUX_TYPE)
    │   └── estado_compartido.h / .cpp
    │
    ├── 📁 sensors/                   # Controladores de sensores físicos
    │   ├── sensor_fsr.h / .cpp       # Lectura ADC, EMA y detección de fuerza alta
    │   └── sensor_oximetro.h / .cpp  # Driver MAX30102, FIFO, AGC y estimación de fs
    │
    ├── 📁 device/                    # Actuadores y guía respiratoria
    │   ├── actuadores.h / .cpp       # Motor y buzzer con prioridad de alarma
    │   └── respiracion_448.h / .cpp  # Máquina de estados 4-4-8
    │
    ├── 📁 health/                    # Evaluación de calidad, persistencia y alarmas
    │   └── evaluador_estado.h / .cpp
    │
    ├── 📁 protocol/                  # Serialización JSON sin heap (snprintf)
    │   └── json_telemetria.h / .cpp
    │
    └── 📁 network/                   # Punto de acceso WiFi, HTTP y Server-Sent Events
        ├── pagina_web.h              # Dashboard HTML/CSS/JS en PROGMEM
        └── servidor_web.h / .cpp
```

---

## 🚀 Instalación y Uso (Arduino IDE)

1. **Instalar soporte de placa:** Agregar el paquete `esp32` de Espressif en el Gestor de Tarjetas y seleccionar **ESP32S3 Dev Module**.
2. **Instalar librerías requeridas:**
   * `SparkFun MAX3010x Pulse and Proximity Sensor Library`
   * `ESPAsyncWebServer` y `AsyncTCP` (forks de `ESP32Async`)
3. **Calibrar parámetros (opcional):** Editar únicamente [src/config/calibracion.h](src/config/calibracion.h) con los valores reales de `VCC_MV`, `R_FIJA_OHM` y `TABLA_FSR` medidos en banco.
4. **Compilar y cargar:** Abrir `Tranqui.ino` en Arduino IDE y subir al ESP32-S3.
5. **Conectar al dashboard:**
   * Red WiFi (AP): `RedTranqui`. Contraseña fija: `12345678` (no cambia al reiniciar).
   * Abrir en el navegador la IP impresa en el Monitor Serie (normalmente `http://192.168.4.1`).

---

## 🔐 Seguridad y Limitaciones Actuales

* El punto de acceso usa el SSID `RedTranqui` y la contraseña fija `12345678`. Las órdenes de respiración usan solicitudes `POST` dentro de la red local; no requieren tokens ni consultar el Monitor Serie. La interfaz funciona por HTTP dentro de la red local; no debe exponerse a Internet ni utilizarse como canal clínico seguro sin TLS, autenticación y revisión de seguridad.

* **Pendiente de implementación:**
  * Respaldo por **Bluetooth (BLE)** hacia aplicación móvil y sincronización con dashboard clínico centralizado.
  * Interoperabilidad clínica (**HL7 FHIR**) y adecuación normativa para dispositivos médicos (**IEC 60601**, **IEC 62304**, **ISO/IEC 27001** y reglamentos técnicos nacionales **SRS / RTS** de El Salvador).
* **Limitaciones técnicas del prototipo:**
  * La VFC (`RMSSD` / `SDNN`) a 100 Hz tiene resolución temporal de ~10 ms (valor orientativo, no diagnóstico).
  * El consumo con WiFi AP activo ronda `100–150 mA`, limitando la autonomía con baterías LiPo pequeñas.

---

## 👥 Autores
* **Emanuel Domínguez**
* **Rodrigo Maldonado**
* **Rodrigo Guandique**
