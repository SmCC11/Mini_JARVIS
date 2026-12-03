#include "TextProcessor.h"
#include <cctype>
#include <sstream>

std::string TextProcessor::normalizar(
    std::string texto
) const {

    for (char& letra : texto) {
        unsigned char codigo = 
            static_cast<unsigned char>(letra);

        if (std::ispunct(codigo)) {
            letra = ' ';
        } else {
            letra = static_cast<char>(std::tolower(codigo));
        }
    }

    return texto;
}

std::vector<std::string> TextProcessor::tokenizar(
    const std::string& texto
) const {

    std::istringstream flujo(normalizar(texto));

    std::vector<std::string> palabras;
    std::string palabra;

    while (flujo >> palabra) {
        palabras.push_back(palabra);
    }

    return palabras;
}

std::vector<double> TextProcessor::vectorizar(
    const std::string& texto,
    const std::vector<std::string>& vocabulario
) const {

    std::vector<std::string> palabras = tokenizar(texto);
    std::vector<double> entrada;

    for (const std::string& termino : vocabulario) {
        double presente = 0.0;

        for (const std::string& palabra : palabras) {
            if (termino == palabra) {
                presente = 1.0;
                break;
            }
        }

        entrada.push_back(presente);
    }

    return entrada;
}