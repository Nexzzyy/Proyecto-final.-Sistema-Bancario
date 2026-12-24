#include "Admin.hpp"

Admin::Admin(const std::string& username, const std::string& password, const std::string& nombreCompleto)
    : Usuario(username, password, nombreCompleto) {}

std::string Admin::getRol() const { return "ADMIN"; }
