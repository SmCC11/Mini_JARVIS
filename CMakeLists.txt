cmake_minimum_required(VERSION 3.16)

project(Mini_JARVIS LANGUAGES CXX)
find_package(Threads REQUIRED)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(Mini_JARVIS
    src/main.cpp
    src/Jarvis.cpp
    src/TextProcessor.cpp
    src/NeuralNetwork.cpp
    src/IntentClassifier.cpp
    src/MemorySystem.cpp
    src/FileManager.cpp
    src/Action.cpp
)

target_include_directories(Mini_JARVIS PRIVATE include)

add_executable(PruebaMatrix tests/PruebaMatrix.cpp)
target_include_directories(PruebaMatrix PRIVATE include)

add_executable(PruebaRed
    tests/PruebaRed.cpp
    src/NeuralNetwork.cpp
)

target_include_directories(PruebaRed PRIVATE include)

add_executable(PruebaClasificador
    tests/PruebaClasificador.cpp
    src/TextProcessor.cpp
    src/NeuralNetwork.cpp
    src/IntentClassifier.cpp
)

target_include_directories(PruebaClasificador PRIVATE include)

target_link_libraries(Mini_JARVIS PRIVATE Threads::Threads)

add_executable(PruebaBusqueda
    tests/PruebaBusqueda.cpp
    src/FileManager.cpp
    src/TextProcessor.cpp
)

target_include_directories(PruebaBusqueda PRIVATE include)
target_link_libraries(PruebaBusqueda PRIVATE Threads::Threads)

enable_testing()

add_test(NAME Matriz COMMAND PruebaMatrix)
add_test(NAME RedNeuronal COMMAND PruebaRed)
add_test(NAME Clasificador COMMAND PruebaClasificador)
add_test(NAME Busqueda COMMAND PruebaBusqueda)

set_tests_properties(
    Matriz RedNeuronal Clasificador Busqueda
    PROPERTIES WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
)