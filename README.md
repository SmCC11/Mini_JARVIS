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
cmake -S . -B build -G Ninja -DCMAKE_CXX_COMPILER=g++ -DCMAKE_CXX_EXTENSIONS=OFF "-DCMAKE_CXX_FLAGS=-Wall"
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

Ejemplo de una conversación (con el modelo previamente preparado):

```text
Usuario: hola
Jarvis: Hola, Samuel.

Usuario: salir
Jarvis: Hasta pronto, Samuel.
```

Para realizar búsquedas, colocar archivos .txt dentro de la carpeta
`data/documentos/`. Incluí `ejemplo_demo.txt` para reproducir la demo:
escribir `buscar archivo` y, cuando Jarvis pregunte qué buscar,
escribir `calculo`. Se mostrará el archivo y la línea que coincide.

Para comprobar la memoria, escribir `guardar dato`, introducir la clave
`demo_examen` y el valor `3 de diciembre`. Cerrar con `salir`, volver a
ejecutar el programa y escribir `consultar memoria` seguido de `demo_examen`.
El dato debe aparecer de nuevo. Una instrucción desconocida como `qzxv123`
o una búsqueda vacía debe mostrar un mensaje de error y permitir continuar.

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

## Benchmark

Ejecutar desde la raíz del proyecto, después de compilar:

En Windows:

```powershell
.\build\PruebaBusqueda.exe
```

En Linux:

```bash
./build/PruebaBusqueda
```

La prueba genera automáticamente 100 archivos en `build/documentos_prueba/`,
realiza cinco búsquedas secuenciales y cinco concurrentes, comprueba que
las 300 coincidencias sean iguales y muestra los tiempos promedio y el
speedup.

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
