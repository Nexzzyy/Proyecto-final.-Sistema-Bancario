#ifndef BANCO_HPP
#define BANCO_HPP

#include <memory>
#include <vector>
#include <string>
#include "Admin.hpp"
#include "Trabajador.hpp"
#include "Cliente.hpp"
#include "CuentaAhorros.hpp"
#include "CuentaCorriente.hpp"
#include "ModelosAux.hpp"

class Banco {
private:
    std::string nombre;
    std::shared_ptr<Admin> adminSemilla;
    std::vector<std::shared_ptr<Trabajador>> trabajadores;
    std::vector<std::shared_ptr<Cliente>> clientes;
    std::vector<ConvenioPago> convenios;
    std::vector<PQR> pqrs;
    int nextNumeroCuenta;
    int nextPqrId;

    void inicializarConvenios();
    void menuAdmin();
    void menuTrabajador(const std::shared_ptr<Trabajador>& trab);
    void menuCliente(const std::shared_ptr<Cliente>& cli);

    void subMenuCuentas(const std::shared_ptr<Cliente>& cli);
    void subMenuTransferencias(const std::shared_ptr<Cliente>& cli);
    void subMenuPagos(const std::shared_ptr<Cliente>& cli);
    void subMenuFuncionesPorTipo(const std::shared_ptr<Cliente>& cli);
    void subMenuTarjeta(const std::shared_ptr<Cliente>& cli);
    void subMenuSeguridadYSoporte(const std::shared_ptr<Cliente>& cli);

    std::shared_ptr<Cuenta> buscarCuentaGlobal(const std::string& numeroCuenta);

public:
    explicit Banco(const std::string& nombre = "Banco Consola POO");
    ~Banco() = default;

    void ejecutar();
};

#endif
