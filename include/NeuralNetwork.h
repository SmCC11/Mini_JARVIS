#pragma once

#include "Matrix.h"
#include <string> 
class NeuralNetwork {
private:
    int entradas;
    int ocultas;
    int salidas;

    Matrix<double> W1;
    Matrix<double> W2;

    Matrix<double> B1;
    Matrix<double> B2;

    double learningRate;

    void inicializarPesos();

public:
    NeuralNetwork(int e, int o, int s, double lr);

    Matrix<double> forward(
        const Matrix<double>& entrada
    ) const;
    
    double entrenar(
        const Matrix<double>& entrada,
        int objetivo
    );

    void guardarModelo(const std::string& ruta,
                   const std::string& firma) const;

    bool cargarModelo(const std::string& ruta,
                  const std::string& firma);
};