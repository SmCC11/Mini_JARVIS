#pragma once

#include <string>
#include <vector>
using namespace std;

class TextProcessor {
public:
    std::string normalizar(std::string texto) const;

    std::vector<std::string> tokenizar(
        const std::string& texto
    ) const;
    std::vector<double> vectorizar(
    const std::string& texto,
    const std::vector<std::string>& vocabulario
    ) const;
};