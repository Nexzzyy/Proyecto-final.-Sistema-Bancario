#include "Movimiento.hpp"
#include "Utils.hpp"
#include <iostream>
#include <iomanip>
#include <sstream>

std::string estadoMovimientoToString(EstadoMovimiento e) {
    switch (e) {
        case EstadoMovimiento::APLICADA: return "APLICADA";
        case EstadoMovimiento::PROGRAMADA: return "PROGRAMADA";
        case EstadoMovimiento::EN_CANJE: return "EN_CANJE";
        case EstadoMovimiento::RECHAZADA: return "RECHAZADA";
    }
    return "DESCONOCIDO";
}

std::string tipoMovimientoToString(TipoMovimiento t) {
    return (t == TipoMovimiento::DEBITO) ? "DEBITO" : "CREDITO";
}

Movimiento::Movimiento(int id, TipoMovimiento tipo, double monto, const std::string& concepto,
                       const std::string& canal, const std::string& referencia,
                       const std::string& destinatario, EstadoMovimiento estado,
                       const std::string& fechaHora)
    : id(id),
      fechaHora(fechaHora.empty() ? obtenerFechaHoraActual() : fechaHora),
      tipo(tipo),
      monto(monto),
      concepto(concepto),
      canal(canal),
      referencia(referencia),
      destinatario(destinatario),
      estado(estado) {}

int Movimiento::getId() const { return id; }
std::string Movimiento::getFechaHora() const { return fechaHora; }
TipoMovimiento Movimiento::getTipo() const { return tipo; }
double Movimiento::getMonto() const { return monto; }
std::string Movimiento::getConcepto() const { return concepto; }
std::string Movimiento::getCanal() const { return canal; }
std::string Movimiento::getReferencia() const { return referencia; }
std::string Movimiento::getDestinatario() const { return destinatario; }
EstadoMovimiento Movimiento::getEstado() const { return estado; }

void Movimiento::setEstado(EstadoMovimiento nuevoEstado) {
    estado = nuevoEstado;
}

void Movimiento::mostrarResumen() const {
    std::cout << "[" << id << "] " << fechaHora
              << " | " << tipoMovimientoToString(tipo)
              << " | $" << std::fixed << std::setprecision(2) << monto
              << " | " << estadoMovimientoToString(estado)
              << " | " << concepto << "\n";
}

void Movimiento::mostrarDetalle() const {
    std::cout << "\n--- COMPROBANTE DE TRANSACCION ---\n"
              << "ID Movimiento : " << id << "\n"
              << "Fecha y Hora  : " << fechaHora << "\n"
              << "Tipo          : " << tipoMovimientoToString(tipo) << "\n"
              << "Monto         : $" << std::fixed << std::setprecision(2) << monto << "\n"
              << "Concepto      : " << concepto << "\n"
              << "Canal Origen  : " << canal << "\n"
              << "Referencia    : " << referencia << "\n"
              << "Destino/Com.  : " << destinatario << "\n"
              << "Estado        : " << estadoMovimientoToString(estado) << "\n"
              << "----------------------------------\n";
}

std::string Movimiento::toCSV() const {
    std::ostringstream oss;
    oss << id << "," << fechaHora << "," << tipoMovimientoToString(tipo) << ","
        << std::fixed << std::setprecision(2) << monto << ","
        << "\"" << concepto << "\"," << canal << "," << referencia << ","
        << "\"" << destinatario << "\"," << estadoMovimientoToString(estado);
    return oss.str();
}
