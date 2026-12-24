#ifndef CUENTAAHORROS_HPP
#define CUENTAAHORROS_HPP

#include "Cuenta.hpp"
#include "Bolsillo.hpp"
#include <vector>

class CuentaAhorros : public Cuenta {
private:
    double tasaInteresMensual;
    std::vector<Bolsillo> bolsillos;
    int siguienteIdBolsillo;

public:
    CuentaAhorros(const std::string& numero, const std::string& titular,
                  double saldoInicial = 0.0, double tasaInteresMensual = 0.012);
    ~CuentaAhorros() override = default;

    std::string getTipoCuenta() const override;
    bool puedeRetirar(double monto) const override;
    bool retirar(double monto, const std::string& concepto, const std::string& canal,
                 const std::string& ref, const std::string& destino) override;

    double abonarIntereses();
    void crearBolsillo(const std::string& nombre, double meta, bool bloquearRetiro);
    bool depositarBolsillo(int idBolsillo, double monto);
    bool retirarBolsillo(int idBolsillo, double monto);
    void listarBolsillos() const;
    double getTotalEnBolsillos() const;
};

#endif
