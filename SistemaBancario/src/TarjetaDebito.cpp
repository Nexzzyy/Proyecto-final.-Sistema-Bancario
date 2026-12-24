#include "TarjetaDebito.hpp"
#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <sstream>

TarjetaDebito::TarjetaDebito(const std::string& numero)
    : numeroTarjeta(numero),
      estado(EstadoTarjeta::ACTIVA),
      comprasInternacionales(false),
      ecommerce(true),
      contactless(true),
      topeRetiroDiario(2000000.0),
      topeCompraDiario(3000000.0),
      topeTransferenciaDiario(5000000.0),
      maxTransaccionesDiarias(10),
      pin(""),
      pinAsignado(false),
      ultimoOTP("") {}

std::string TarjetaDebito::getNumeroEnmascarado() const {
    if (numeroTarjeta.size() <= 4) return numeroTarjeta;
    return "**** **** **** " + numeroTarjeta.substr(numeroTarjeta.size() - 4);
}

EstadoTarjeta TarjetaDebito::getEstado() const { return estado; }

std::string TarjetaDebito::getEstadoString() const {
    switch (estado) {
        case EstadoTarjeta::ACTIVA: return "ACTIVA";
        case EstadoTarjeta::CONGELADA: return "CONGELADA";
        case EstadoTarjeta::BLOQUEADA_DEFINITIVA: return "BLOQUEADA_DEFINITIVA";
    }
    return "DESCONOCIDA";
}

void TarjetaDebito::congelar() {
    if (estado == EstadoTarjeta::ACTIVA) {
        estado = EstadoTarjeta::CONGELADA;
    }
}

void TarjetaDebito::descongelar() {
    if (estado == EstadoTarjeta::CONGELADA) {
        estado = EstadoTarjeta::ACTIVA;
    }
}

void TarjetaDebito::bloquearDefinitivo() {
    estado = EstadoTarjeta::BLOQUEADA_DEFINITIVA;
}

void TarjetaDebito::configurarUsos(bool intl, bool ecom, bool ctless) {
    comprasInternacionales = intl;
    ecommerce = ecom;
    contactless = ctless;
}

void TarjetaDebito::configurarTopes(double retiro, double compra, double transf, int maxTx) {
    if (retiro >= 0) topeRetiroDiario = retiro;
    if (compra >= 0) topeCompraDiario = compra;
    if (transf >= 0) topeTransferenciaDiario = transf;
    if (maxTx > 0) maxTransaccionesDiarias = maxTx;
}

bool TarjetaDebito::asignarOCambiarPIN(const std::string& pinActual, const std::string& nuevoPin) {
    if (nuevoPin.size() != 4) return false;
    for (char c : nuevoPin) {
        if (c < '0' || c > '9') return false;
    }
    if (pinAsignado && pin != pinActual) {
        return false;
    }
    pin = nuevoPin;
    pinAsignado = true;
    return true;
}

bool TarjetaDebito::validarPIN(const std::string& intento) const {
    return pinAsignado && pin == intento;
}

bool TarjetaDebito::tienePinAsignado() const { return pinAsignado; }

std::string TarjetaDebito::generarOTP() {
    int code = 100000 + (std::rand() % 900000);
    std::ostringstream oss;
    oss << code;
    ultimoOTP = oss.str();
    return ultimoOTP;
}

void TarjetaDebito::mostrarResumen() const {
    std::cout << "\n--- TARJETA DEBITO ---\n"
              << "Numero            : " << getNumeroEnmascarado() << "\n"
              << "Estado            : " << getEstadoString() << "\n"
              << "PIN configurado   : " << (pinAsignado ? "SI (****)" : "NO") << "\n"
              << "Internacionales   : " << (comprasInternacionales ? "ACTIVO" : "INACTIVO") << "\n"
              << "E-commerce        : " << (ecommerce ? "ACTIVO" : "INACTIVO") << "\n"
              << "Contactless       : " << (contactless ? "ACTIVO" : "INACTIVO") << "\n"
              << std::fixed << std::setprecision(2)
              << "Tope Retiro       : $" << topeRetiroDiario << "\n"
              << "Tope Compra       : $" << topeCompraDiario << "\n"
              << "Tope Transferencia: $" << topeTransferenciaDiario << "\n"
              << "Max Tx Diarias    : " << maxTransaccionesDiarias << "\n"
              << "----------------------\n";
}
