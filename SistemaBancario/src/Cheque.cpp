#include "Cheque.hpp"
#include <iostream>
#include <iomanip>

Cheque::Cheque(int numero, const std::string& beneficiario, double monto, EstadoCheque estado)
    : numero(numero), beneficiario(beneficiario), monto(monto), estado(estado) {}

int Cheque::getNumero() const { return numero; }
std::string Cheque::getBeneficiario() const { return beneficiario; }
double Cheque::getMonto() const { return monto; }
EstadoCheque Cheque::getEstado() const { return estado; }

std::string Cheque::getEstadoString() const {
    switch (estado) {
        case EstadoCheque::EN_CANJE: return "EN_CANJE";
        case EstadoCheque::PAGADO: return "PAGADO";
        case EstadoCheque::ANULADO: return "ANULADO";
    }
    return "DESCONOCIDO";
}

void Cheque::setEstado(EstadoCheque e) { estado = e; }

void Cheque::mostrar() const {
    std::cout << "Cheque #" << numero
              << " | Beneficiario: " << beneficiario
              << std::fixed << std::setprecision(2)
              << " | Monto: $" << monto
              << " | Estado: " << getEstadoString() << "\n";
}
