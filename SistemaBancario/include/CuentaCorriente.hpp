#ifndef CUENTACORRIENTE_HPP
#define CUENTACORRIENTE_HPP

#include "Cuenta.hpp"
#include "Cheque.hpp"
#include <vector>

class CuentaCorriente : public Cuenta {
private:
    double cupoSobregiro;
    double sobregiroUsado;
    int diasSobregiro;
    int siguienteNumCheque;
    std::vector<Cheque> cheques;

public:
    CuentaCorriente(const std::string& numero, const std::string& titular,
                    double saldoInicial = 0.0, double cupoSobregiro = 1000000.0);
    ~CuentaCorriente() override = default;

    std::string getTipoCuenta() const override;
    bool puedeRetirar(double monto) const override;
    bool retirar(double monto, const std::string& concepto, const std::string& canal,
                 const std::string& ref, const std::string& destino) override;
    bool depositar(double monto, const std::string& concepto, const std::string& canal,
                   const std::string& ref, const std::string& origen, bool enCanje = false) override;

    double getCupoSobregiro() const;
    double getSobregiroUsado() const;
    double getCupoDisponible() const;
    double getInteresesSobregiro() const;

    int emitirCheque(const std::string& beneficiario, double monto);
    bool ordenNoPagoCheque(int numCheque);
    bool pagarCheque(int numCheque);
    void listarCheques() const;
    void mostrarSobregiro() const;
};

#endif
