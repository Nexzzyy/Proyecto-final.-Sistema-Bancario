#include "CuentaCorriente.hpp"
#include <iostream>
#include <iomanip>

CuentaCorriente::CuentaCorriente(const std::string& numero, const std::string& titular,
                                 double saldoInicial, double cupoSobregiro)
    : Cuenta(numero, titular, saldoInicial),
      cupoSobregiro(cupoSobregiro),
      sobregiroUsado(0.0),
      diasSobregiro(0),
      siguienteNumCheque(1001) {}

std::string CuentaCorriente::getTipoCuenta() const { return "CORRIENTE"; }

bool CuentaCorriente::puedeRetirar(double monto) const {
    return (estado == EstadoCuenta::ACTIVA && monto > 0 && monto <= (saldoDisponible + getCupoDisponible()));
}

bool CuentaCorriente::retirar(double monto, const std::string& concepto, const std::string& canal,
                              const std::string& ref, const std::string& destino) {
    if (!puedeRetirar(monto)) {
        registrarMovimiento(TipoMovimiento::DEBITO, monto, concepto, canal, ref, destino, EstadoMovimiento::RECHAZADA);
        return false;
    }
    if (monto <= saldoDisponible) {
        saldoDisponible -= monto;
    } else {
        double faltante = monto - saldoDisponible;
        saldoDisponible = 0.0;
        sobregiroUsado += faltante;
        if (diasSobregiro == 0) diasSobregiro = 1;
    }
    registrarMovimiento(TipoMovimiento::DEBITO, monto, concepto, canal, ref, destino, EstadoMovimiento::APLICADA);
    return true;
}

bool CuentaCorriente::depositar(double monto, const std::string& concepto, const std::string& canal,
                                const std::string& ref, const std::string& origen, bool enCanje) {
    if (estado != EstadoCuenta::ACTIVA || monto <= 0) {
        registrarMovimiento(TipoMovimiento::CREDITO, monto, concepto, canal, ref, origen, EstadoMovimiento::RECHAZADA);
        return false;
    }
    if (enCanje) {
        return Cuenta::depositar(monto, concepto, canal, ref, origen, true);
    }
    double restante = monto;
    if (sobregiroUsado > 0) {
        if (restante >= sobregiroUsado) {
            restante -= sobregiroUsado;
            sobregiroUsado = 0.0;
            diasSobregiro = 0;
        } else {
            sobregiroUsado -= restante;
            restante = 0.0;
        }
    }
    saldoDisponible += restante;
    registrarMovimiento(TipoMovimiento::CREDITO, monto, concepto, canal, ref, origen, EstadoMovimiento::APLICADA);
    return true;
}

double CuentaCorriente::getCupoSobregiro() const { return cupoSobregiro; }
double CuentaCorriente::getSobregiroUsado() const { return sobregiroUsado; }
double CuentaCorriente::getCupoDisponible() const { return cupoSobregiro - sobregiroUsado; }
double CuentaCorriente::getInteresesSobregiro() const { return sobregiroUsado * 0.025 * diasSobregiro; }

int CuentaCorriente::emitirCheque(const std::string& beneficiario, double monto) {
    if (!puedeRetirar(monto)) return -1;
    int num = siguienteNumCheque++;
    cheques.emplace_back(num, beneficiario, monto, EstadoCheque::EN_CANJE);
    saldoBloqueado += monto;
    registrarMovimiento(TipoMovimiento::DEBITO, monto, "Cheque emitido #" + std::to_string(num),
                        "CHEQUERA", "CHQ-" + std::to_string(num), beneficiario, EstadoMovimiento::EN_CANJE);
    return num;
}

bool CuentaCorriente::ordenNoPagoCheque(int numCheque) {
    for (auto& c : cheques) {
        if (c.getNumero() == numCheque && c.getEstado() == EstadoCheque::EN_CANJE) {
            c.setEstado(EstadoCheque::ANULADO);
            if (saldoBloqueado >= c.getMonto()) saldoBloqueado -= c.getMonto();
            registrarMovimiento(TipoMovimiento::CREDITO, c.getMonto(),
                                "Orden de no pago cheque #" + std::to_string(numCheque),
                                "CHEQUERA", "CHQ-ANUL-" + std::to_string(numCheque),
                                titularNombre, EstadoMovimiento::APLICADA);
            return true;
        }
    }
    return false;
}

bool CuentaCorriente::pagarCheque(int numCheque) {
    for (auto& c : cheques) {
        if (c.getNumero() == numCheque && c.getEstado() == EstadoCheque::EN_CANJE) {
            if (saldoBloqueado >= c.getMonto()) saldoBloqueado -= c.getMonto();
            c.setEstado(EstadoCheque::PAGADO);
            retirar(c.getMonto(), "Pago de cheque #" + std::to_string(numCheque),
                    "CHEQUERA", "CHQ-PAG-" + std::to_string(numCheque), c.getBeneficiario());
            return true;
        }
    }
    return false;
}

void CuentaCorriente::listarCheques() const {
    if (cheques.empty()) {
        std::cout << "No hay cheques registrados.\n";
        return;
    }
    for (const auto& c : cheques) c.mostrar();
}

void CuentaCorriente::mostrarSobregiro() const {
    std::cout << "\n--- ESTADO DE SOBREGIRO ---\n"
              << std::fixed << std::setprecision(2)
              << "Cupo Aprobado      : $" << cupoSobregiro << "\n"
              << "Sobregiro Usado    : $" << sobregiroUsado << "\n"
              << "Cupo Disponible    : $" << getCupoDisponible() << "\n"
              << "Dias Utilizados    : " << diasSobregiro << "\n"
              << "Intereses Causados : $" << getInteresesSobregiro() << "\n"
              << "---------------------------\n";
}
