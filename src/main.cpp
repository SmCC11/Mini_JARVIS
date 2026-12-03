#include "Jarvis.h"
#include <iostream>
#include <exception>

int main() {
    try {
        Jarvis asistente;
        asistente.iniciar();
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << std::endl;
        return 1;
    }

    return 0;
}