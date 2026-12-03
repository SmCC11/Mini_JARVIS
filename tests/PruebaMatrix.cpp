#include <iostream>
#include "Matrix.h"
using namespace std;

int main() {
    Matrix<int> A(2, 2);
    Matrix<int> B(2, 2);

    for (int i = 0; i < 4; i++) {
        A[i] = i + 1;
        B[i] = i + 5;
    }

    cout << "Matriz A:\n" << A << endl;
    cout << "Matriz B:\n" << B << endl;

    cout << "Suma:\n" << (A + B) << endl;
    cout << "Multiplicacion:\n" << (A * B) << endl;

    return 0;
}