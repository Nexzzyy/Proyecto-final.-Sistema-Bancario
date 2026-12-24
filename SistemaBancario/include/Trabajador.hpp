#ifndef TRABAJADOR_HPP
#define TRABAJADOR_HPP

#include "Usuario.hpp"

class Trabajador : public Usuario {
private:
    std::string cargo;

public:
    Trabajador(const std::string& username, const std::string& password,
               const std::string& nombreCompleto, const std::string& cargo);
    ~Trabajador() override = default;

    std::string getCargo() const;
    std::string getRol() const override;
};

#endif
