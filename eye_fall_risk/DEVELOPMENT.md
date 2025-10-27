# EyeFallRisk - Documentación de Desarrollo

## Resumen del Proyecto

EyeFallRisk es un MVP (Minimum Viable Product) para seguimiento pupilar y evaluación de riesgo de caídas, desarrollado en C++17 usando Qt6 y OpenCV.

## Arquitectura del Proyecto

### Componentes Principales

1. **CameraCapture** (`camera_capture.h/cpp`)
   - Manejo simplificado de cámara basado en CameraManager del proyecto PupilTrackerDemo
   - Captura de video en tiempo real usando OpenCV
   - Resolución configurable (por defecto 640x480)

2. **PupilDetection** (`pupil_detection.h/cpp`)
   - Detección de pupila basada en PupilTracker
   - Modo simulación para MVP (datos realistas generados algorítmicamente)
   - Detección real opcional usando HoughCircles de OpenCV
   - Estructura PupilData para almacenar resultados

3. **StimuliController** (`stimuli_controller.h/cpp`)
   - Control de estímulos visuales
   - Punto rojo que se mueve cada 2 segundos
   - 6 posiciones predefinidas (esquinas + centro superior/inferior)
   - Registro de timestamp y posición

4. **MainWindow** (`mainwindow.h/cpp`)
   - Interfaz de usuario principal
   - Integración de cámara, detección pupilar y estímulos
   - Timer Qt6 para actualización de frames (~30 FPS)
   - Controles de test (Start/Stop/Export)
   - Visualización en tiempo real

5. **OculomotorAnalyzer** (`oculomotor_analyzer.h/cpp`)
   - Análisis básico de métricas oculomotoras
   - Cálculo de latencia, drift, diámetro promedio
   - Filtrado de datos válidos

6. **RiskScore** (`oculomotor_analyzer.h/cpp`)
   - Evaluación de riesgo de caídas
   - Categorías: LOW_RISK, MODERATE_RISK, HIGH_RISK
   - Algoritmo basado en latencia, drift y confianza

7. **ReportGenerator** (`report_generator.h/cpp`)
   - Exportación de datos a CSV
   - Incluye metadatos, datos de pupila y estímulos
   - Formato compatible con análisis posterior

## Flujo de Trabajo

### Proceso de Test

1. **Inicio de Test**
   - Se abre la cámara (640x480, 30 FPS)
   - Se inicializa el controlador de estímulos
   - Se activa el timer para updateFrame() cada ~33ms
   - Se limpia el vector de datos

2. **Captura de Frame** (cada 33ms)
   - Captura frame de cámara
   - Detecta pupila (simulación o real)
   - Actualiza estímulo si han pasado 2 segundos
   - Dibuja estímulo (círculo rojo) y detección pupilar (círculo verde)
   - Almacena datos en vectores
   - Actualiza visualización

3. **Finalización de Test**
   - Después de 30 segundos o al presionar Stop
   - Analiza datos recopilados
   - Calcula métricas oculomotoras
   - Evalúa riesgo de caídas
   - Muestra resultados en UI

4. **Exportación**
   - Genera archivo CSV con todos los datos
   - Incluye metadatos de la sesión
   - Formato timestamp legible

## Configuración de Desarrollo

### Prerequisitos

- **Qt6** (versión 6.9.3 recomendada)
  - Ubicación: `C:\Qt\6.9.3\msvc2022_64`
  - Componentes: Core, Widgets, Gui

- **OpenCV** (versión 4.11.0)
  - Instalado via vcpkg
  - Ubicación: `C:\vcpkg\installed\x64-windows`

- **Visual Studio 2022**
  - Community Edition suficiente
  - Compilador MSVC 19.44+

- **CMake** (versión 3.16+)

### Compilación

```cmd
# Configuración
cd build
cmake .. -G "Visual Studio 17 2022" -A x64 ^
  -DQt6_DIR="C:\Qt\6.9.3\msvc2022_64\lib\cmake\Qt6" ^
  -DCMAKE_TOOLCHAIN_FILE="C:\vcpkg\scripts\buildsystems\vcpkg.cmake"

# Compilación
cmake --build . --config Release
```

### Scripts de Automatización

- **build.bat**: Compilación automática con configuración correcta
- **run.bat**: Ejecución directa del aplicativo compilado

## Estructura de Datos

### PupilData
```cpp
struct PupilData {
    double diameter;        // Diámetro en píxeles
    QPointF center;        // Centro (x, y)
    double confidence;     // Confianza (0.0-1.0)
    qint64 timestamp;      // Timestamp en ms
    bool isValid;          // Validez de la detección
}
```

### StimulusEvent
```cpp
struct StimulusEvent {
    QPoint position;       // Posición (x, y)
    double timestamp;      // Timestamp en segundos
}
```

### OculomotorMetrics
```cpp
struct OculomotorMetrics {
    double latencyMs;          // Latencia promedio
    double driftPx;            // Drift promedio
    double averageDiameter;    // Diámetro promedio
    int totalSamples;          // Muestras totales
    double confidenceAvg;      // Confianza promedio
}
```

## Configuración de Test

### Parámetros por Defecto

- **Resolución de cámara**: 640x480 píxeles
- **Frame rate**: ~30 FPS (timer de 33ms)
- **Duración de test**: 30 segundos
- **Intervalo de estímulo**: 2 segundos
- **Posiciones de estímulo**: 6 puntos fijos
- **Modo de detección**: Simulación (para MVP)

### Métricas Calculadas

1. **Latencia**: Tiempo entre cambio de estímulo y respuesta pupilar
2. **Drift**: Distancia promedio entre posición esperada y real
3. **Diámetro**: Tamaño promedio de pupila detectada
4. **Confianza**: Calidad promedio de las detecciones

### Evaluación de Riesgo

- **Riesgo Bajo**: Latencia < 300ms, Drift < 25px, Confianza > 0.5
- **Riesgo Moderado**: Métricas intermedias
- **Riesgo Alto**: Latencia > 500ms, Drift > 50px, Confianza < 0.5

## Extensiones Futuras

### Funcionalidades Planeadas

1. **Detección Real de Pupila**
   - Implementación completa de algoritmos OpenCV
   - Filtros adaptativos
   - Calibración automática

2. **Métricas Avanzadas**
   - Análisis de microsacadas
   - Velocidad de seguimiento
   - Patrón de fijación
   - Estabilidad de gaze

3. **Interfaz Mejorada**
   - Gráficos en tiempo real
   - Configuración de parámetros
   - Múltiples modos de test
   - Dashboard de métricas

4. **Exportación Avanzada**
   - Reportes PDF con gráficos
   - Bases de datos
   - Integración con sistemas clínicos
   - Comparación longitudinal

5. **Validación Clínica**
   - Estudios con pacientes reales
   - Correlación con evaluaciones clínicas
   - Optimización de algoritmos
   - Establecimiento de normativas

## Limitaciones Actuales del MVP

1. **Detección Simulada**: No hay detección real de pupila implementada
2. **Test Fijo**: Duración y parámetros no configurables
3. **Métricas Básicas**: Algoritmos simples sin validación clínica
4. **Interfaz Minimalista**: Solo funciones esenciales
5. **Sin Persistencia**: No hay base de datos ni historial
6. **Sin Validación**: Falta validación médica y científica

## Notas de Implementación

### Thread Safety
- Uso de QMutex en componentes críticos
- Acceso seguro a datos compartidos entre hilos

### Gestión de Memoria
- RAII pattern con objetos Qt
- Cleanup automático en destructores

### Manejo de Errores
- Validación de entrada de cámara
- Verificación de archivos de exportación
- Mensajes de error informativos

### Performance
- Timer optimizado para 30 FPS
- Procesamiento eficiente de frames
- Mínima latencia en detección