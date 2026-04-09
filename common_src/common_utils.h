#ifndef COMMON_UTILS_H
#define COMMON_UTILS_H

#include <algorithm>
#include <string>

namespace Utils {
inline std::string a_minusculas(const std::string& s) {
    std::string resultado = s;
    std::transform(resultado.begin(), resultado.end(), resultado.begin(), ::tolower);
    return resultado;
}
}  // namespace Utils

#endif
