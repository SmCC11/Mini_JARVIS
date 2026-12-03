#include "Action.h"
#include <iostream>
using namespace std;

bool GreetingAction::ejecutar() {
    cout << "Jarvis: Hola, Samuel." << endl;
    return true;
}

bool ExitAction::ejecutar() {
    cout << "Jarvis: Hasta pronto, Samuel." << endl;
    return false;
}

MemoryAction::MemoryAction(
    MemorySystem& sistema, bool guardar
) : memoria(sistema), modoGuardar(guardar) {
}

bool MemoryAction::ejecutar() {
    string clave, valor;

    if (modoGuardar) {
        cout << "Jarvis: Que dato quieres guardar? ";
        if (!getline(cin, clave)) return false;

        cout << "Jarvis: Que debo recordar? ";
        if (!getline(cin, valor)) return false;

        memoria.guardar(clave, valor);

        cout << "Jarvis: Informacion guardada." << endl;
    } else {
        cout << "Jarvis: Que dato quieres consultar? ";
        if (!getline(cin, clave)) return false;

        if (memoria.consultar(clave, valor)) {
            cout << "Jarvis: " << valor << endl;
        } else {
            cout << "Jarvis: No recuerdo ese dato." << endl;
        }
    }

    return true;
}

SearchAction::SearchAction(
    const FileManager& archivos
) : gestor(archivos) {
}

bool SearchAction::ejecutar() {
    string termino;

    cout << "Jarvis: Que informacion quieres buscar? ";
    if (!getline(cin, termino)) return false;

    auto resultados = gestor.buscarConcurrente(termino, 4);

    cout << "Coincidencias: " << resultados.size() << endl;

    for (const auto& resultado : resultados) {
        cout << resultado.archivo
             << " - Linea " << resultado.linea
             << ": " << resultado.contenido << endl;
    }

    return true;
}