# Mini_JARVIS
Asistente local en C++ con red neuronal, memoria persistente y búsqueda de archivos.

# Mini_JARVIS

Asistente local desarrollado en C++ como proyecto final de
Programación Avanzada.

**Autor:** Samuel Esteban Castillo Corona  
**Carrera:** Ingeniería en Inteligencia Artificial

## Descripción

Mini_JARVIS es un asistente de consola que utiliza una red
neuronal desarrollada desde cero para identificar las
intenciones del usuario y ejecutar diferentes acciones.

El programa funciona localmente, sin conexión a Internet
y sin utilizar APIs externas de inteligencia artificial.

## Funcionalidades

- Clasificación de intenciones mediante una red neuronal.
- Procesamiento y vectorización de texto.
- Memoria persistente en archivos binarios.
- Guardado y carga del modelo neuronal.
- Búsqueda de información dentro de archivos de texto.
- Búsqueda concurrente mediante cuatro hilos.
- Manejo de excepciones.
- Medición de tiempos de ejecución.

## Requisitos

- Compilador compatible con C++17.
- CMake.
- Ninja.
- Git.

## Compilación

Desde la carpeta principal del proyecto:

```bash
cmake -S . -B build -G Ninja
cmake --build build
```

## Ejecución

En Windows:

```powershell
.\build\Mini_JARVIS.exe
```

En Linux:

```bash
./build/Mini_JARVIS
```

## Ejemplos de instrucciones

- hola
- guardar dato
- consultar memoria
- buscar archivo
- salir

Para realizar búsquedas, colocar archivos .txt dentro
de la carpeta data/documentos/.

## Arquitectura

- Jarvis: coordinación general del asistente.
- TextProcessor: procesamiento de texto.
- IntentClassifier: clasificación de intenciones.
- NeuralNetwork: entrenamiento y predicción.
- Matrix<T>: operaciones matriciales y memoria dinámica.
- MemorySystem: almacenamiento persistente.
- FileManager: búsqueda secuencial y concurrente.
- Action: clase abstracta para los comportamientos.

## Pruebas

```bash
ctest --test-dir build --output-on-failure
```

El proyecto también cuenta con pruebas automatizadas
mediante GitHub Actions y AddressSanitizer.

## Resultados

| Prueba | Resultado |
|---|---:|
| Archivos analizados | 100 |
| Coincidencias | 300 |
| Hilos utilizados | 4 |
| Búsqueda secuencial | 122.365 ms |
| Búsqueda concurrente | 49.279 ms |
| Speedup | 2.483x |
| Pruebas CTest aprobadas | 4/4 |

Los tiempos pueden variar dependiendo del equipo utilizado.

## Limitaciones

El asistente reconoce un conjunto limitado de intenciones.
No genera texto libre ni funciona como un modelo de lenguaje
generativo. Actualmente solo realiza búsquedas en archivos .txt.
