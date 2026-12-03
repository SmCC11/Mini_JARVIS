#pragma once

#include "TextProcessor.h"
#include "NeuralNetwork.h"

enum class Intencion {
    DESCONOCIDA = -1,
    SALUDO = 0,
    BUSCAR_ARCHIVO = 1,
    GUARDAR_MEMORIA = 2,
    CONSULTAR_MEMORIA = 3,
    DESPEDIDA = 4
};

struct Ejemplo {
    std::string texto;
    Intencion intencion;
};

class IntentClassifier {
private:
    TextProcessor procesador;
    std::vector<Ejemplo> ejemplos;
    std::vector<std::string> vocabulario;
    NeuralNetwork red;

    std::vector<std::string> crearVocabulario() const;

    Matrix<double> convertir(
        const std::string& texto
    ) const;

public:
    IntentClassifier();

    void entrenar(int epocas);

    Intencion clasificar(
        const std::string& texto
    ) const;
    bool prepararModelo();
};  