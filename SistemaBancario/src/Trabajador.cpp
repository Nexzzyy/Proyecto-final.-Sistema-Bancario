#include "Trabajador.hpp"

Trabajador::Trabajador(const std::string& username, const std::string& password,
                       const std::string& nombreCompleto, const std::string& cargo)
    : Usuario(username, password, nombreCompleto), cargo(cargo) {}

std::string Trabajador::getCargo() const { return cargo; }
std::string Trabajador::getRol() const { return "TRABAJADOR"; }
