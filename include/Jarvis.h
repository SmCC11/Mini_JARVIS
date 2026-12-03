#pragma once

#include "IntentClassifier.h"
#include "MemorySystem.h"
#include "FileManager.h"

class Jarvis {
private:
    IntentClassifier clasificador;
    MemorySystem memoria;
    FileManager gestorArchivos;

public:
    void iniciar();
}; 