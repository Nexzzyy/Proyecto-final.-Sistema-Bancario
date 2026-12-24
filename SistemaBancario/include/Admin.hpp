#ifndef ADMIN_HPP
#define ADMIN_HPP

#include "Usuario.hpp"

class Admin : public Usuario {
public:
    Admin(const std::string& username, const std::string& password, const std::string& nombreCompleto);
    ~Admin() override = default;
    std::string getRol() const override;
};

#endif
