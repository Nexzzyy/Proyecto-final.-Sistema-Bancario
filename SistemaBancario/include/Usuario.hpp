#ifndef USUARIO_HPP
#define USUARIO_HPP

#include <string>

class Usuario {
protected:
    std::string username;
    std::string password;
    std::string nombreCompleto;
    bool activo;

public:
    Usuario(const std::string& username, const std::string& password, const std::string& nombreCompleto);
    virtual ~Usuario() = default;

    std::string getUsername() const;
    std::string getNombreCompleto() const;
    bool estaActivo() const;

    bool autenticar(const std::string& user, const std::string& pass) const;
    void setActivo(bool estado);
    virtual std::string getRol() const = 0;
};

#endif
