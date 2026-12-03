#include <iostream>
#include "NeuralNetwork.h"
using namespace std;

int main() {
    NeuralNetwork red(6, 4, 5, 0.05);

    Matrix<double> entrada(1, 6);
    entrada[0] = 1.0;

    cout << "Antes del entrenamiento:\n";
    cout << red.forward(entrada);

    for (int epoca = 0; epoca < 500; epoca++) {
        double perdida = red.entrenar(entrada, 0);

        if (epoca % 100 == 0) {
            cout << "Epoca " << epoca
                 << " - Perdida: " << perdida << endl;
        }
    }

    cout << "\nDespues del entrenamiento:\n";
    cout << red.forward(entrada);

    return 0;
}