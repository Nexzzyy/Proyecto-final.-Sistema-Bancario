#ifndef UTILS_HPP
#define UTILS_HPP

#include <string>
#include <iostream>
#include <limits>
#include <ctime>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <cctype>

inline std::string obtenerFechaHoraActual() {
    std::time_t ahora = std::time(nullptr);
    std::tm* tm_info = std::localtime(&ahora);
    std::ostringstream oss;
    oss << std::put_time(tm_info, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

inline std::string obtenerFechaActual() {
    std::time_t ahora = std::time(nullptr);
    std::tm* tm_info = std::localtime(&ahora);
    std::ostringstream oss;
    oss << std::put_time(tm_info, "%Y-%m-%d");
    return oss.str();
}

inline int leerEntero(const std::string& prompt, int minVal = std::numeric_limits<int>::min(), int maxVal = std::numeric_limits<int>::max()) {
    int valor;
    while (true) {
        std::cout << prompt;
        if (std::cin >> valor && valor >= minVal && valor <= maxVal) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return valor;
        }
        std::cout << "Entrada invalida. Intente nuevamente.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

inline double leerDouble(const std::string& prompt, double minVal = 0.0) {
    double valor;
    while (true) {
        std::cout << prompt;
        if (std::cin >> valor && valor >= minVal) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return valor;
        }
        std::cout << "Monto invalido. Intente nuevamente.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

inline std::string leerLinea(const std::string& prompt) {
    std::string s;
    std::cout << prompt;
    std::getline(std::cin, s);
    return s;
}

inline std::string aMinusculas(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c){ return static_cast<char>(std::tolower(c)); });
    return s;
}

inline void pausar() {
    std::cout << "\nPresione ENTER para continuar...";
    std::cin.get();
}

#endif
