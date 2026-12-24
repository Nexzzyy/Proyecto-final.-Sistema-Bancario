#include "CuentaAhorros.hpp"
#include <iostream>

CuentaAhorros::CuentaAhorros(const std::string& numero, const std::string& titular,
                             double saldoInicial, double tasaInteresMensual)
    : Cuenta(numero, titular, saldoInicial),
      tasaInteresMensual(tasaInteresMensual),
      siguienteIdBolsillo(1) {}

std::string CuentaAhorros::getTipoCuenta() const { return "AHORROS"; }

bool CuentaAhorros::puedeRetirar(double monto) const {
    return (estado == EstadoCuenta::ACTIVA && monto > 0 && monto <= saldoDisponible);
}

bool CuentaAhorros::retirar(double monto, const std::string& concepto, const std::string& canal,
                            const std::string& ref, const std::string& destino) {
    if (!puedeRetirar(monto)) {
        registrarMovimiento(TipoMovimiento::DEBITO, monto, concepto, canal, ref, destino, EstadoMovimiento::RECHAZADA);
        return false;
    }
    saldoDisponible -= monto;
    registrarMovimiento(TipoMovimiento::DEBITO, monto, concepto, canal, ref, destino, EstadoMovimiento::APLICADA);
    return true;
}

double CuentaAhorros::abonarIntereses() {
    if (estado != EstadoCuenta::ACTIVA || saldoDisponible <= 0) return 0.0;
    double interes = saldoDisponible * tasaInteresMensual;
    saldoDisponible += interes;
    registrarMovimiento(TipoMovimiento::CREDITO, interes, "Abono intereses mensuales",
                        "SISTEMA", "INT-" + numeroCuenta, titularNombre, EstadoMovimiento::APLICADA);
    return interes;
}

void CuentaAhorros::crearBolsillo(const std::string& nombre, double meta, bool bloquearRetiro) {
    bolsillos.emplace_back(siguienteIdBolsillo++, nombre, meta, bloquearRetiro);
}

bool CuentaAhorros::depositarBolsillo(int idBolsillo, double monto) {
    if (!puedeRetirar(monto)) return false;
    for (auto& b : bolsillos) {
        if (b.getId() == idBolsillo) {
            saldoDisponible -= monto;
            b.depositar(monto);
            registrarMovimiento(TipoMovimiento::DEBITO, monto, "Aporte a bolsillo: " + b.getNombre(),
                                "APP_CONSOLA", "BOL-" + std::to_string(idBolsillo), b.getNombre(),
                                EstadoMovimiento::APLICADA);
            return true;
        }
    }
    return false;
}

bool CuentaAhorros::retirarBolsillo(int idBolsillo, double monto) {
    for (auto& b : bolsillos) {
        if (b.getId() == idBolsillo) {
            if (!b.retirar(monto)) return false;
            saldoDisponible += monto;
            registrarMovimiento(TipoMovimiento::CREDITO, monto, "Retiro de bolsillo: " + b.getNombre(),
                                "APP_CONSOLA", "BOL-" + std::to_string(idBolsillo), titularNombre,
                                EstadoMovimiento::APLICADA);
            return true;
        }
    }
    return false;
}

void CuentaAhorros::listarBolsillos() const {
    if (bolsillos.empty()) {
        std::cout << "No tienes bolsillos creados.\n";
        return;
    }
    for (const auto& b : bolsillos) b.mostrar();
}

double CuentaAhorros::getTotalEnBolsillos() const {
    double total = 0.0;
    for (const auto& b : bolsillos) total += b.getSaldo();
    return total;
}
