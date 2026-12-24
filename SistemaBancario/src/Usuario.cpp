#include "Usuario.hpp"

Usuario::Usuario(const std::string& username, const std::string& password, const std::string& nombreCompleto)
    : username(username), password(password), nombreCompleto(nombreCompleto), activo(true) {}

std::string Usuario::getUsername() const { return username; }
std::string Usuario::getNombreCompleto() const { return nombreCompleto; }
bool Usuario::estaActivo() const { return activo; }

bool Usuario::autenticar(const std::string& user, const std::string& pass) const {
    return activo && (username == user) && (password == pass);
}

void Usuario::setActivo(bool estado) { activo = estado; }
