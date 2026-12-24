#include "Cuenta.hpp"
#include "Utils.hpp"
#include <iostream>
#include <iomanip>
#include <fstream>

Cuenta::Cuenta(const std::string& numero, const std::string& titular, double saldoInicial)
    : numeroCuenta(numero),
      titularNombre(titular),
      alias("Mi cuenta"),
      saldoDisponible(saldoInicial >= 0 ? saldoInicial : 0.0),
      saldoBloqueado(0.0),
      estado(EstadoCuenta::ACTIVA),
      esPrincipal(false),
      siguienteIdMov(1),
      tarjeta("4532010000" + numero) {
    if (saldoInicial > 0) {
        registrarMovimiento(TipoMovimiento::CREDITO, saldoInicial, "Apertura de cuenta",
                            "SUCURSAL", "APE-" + numero, titular, EstadoMovimiento::APLICADA);
    }
}

std::string Cuenta::getNumeroCuenta() const { return numeroCuenta; }
std::string Cuenta::getTitularNombre() const { return titularNombre; }
std::string Cuenta::getAlias() const { return alias; }
double Cuenta::getSaldoDisponible() const { return saldoDisponible; }
double Cuenta::getSaldoBloqueado() const { return saldoBloqueado; }
double Cuenta::getSaldoContable() const { return saldoDisponible + saldoBloqueado; }
EstadoCuenta Cuenta::getEstado() const { return estado; }
bool Cuenta::getEsPrincipal() const { return esPrincipal; }
TarjetaDebito& Cuenta::getTarjeta() { return tarjeta; }
const std::vector<Movimiento>& Cuenta::getMovimientos() const { return movimientos; }

std::string Cuenta::getEstadoString() const {
    switch (estado) {
        case EstadoCuenta::ACTIVA: return "ACTIVA";
        case EstadoCuenta::BLOQUEADA: return "BLOQUEADA";
        case EstadoCuenta::CERRADA: return "CERRADA";
    }
    return "DESCONOCIDA";
}

void Cuenta::setAlias(const std::string& nuevoAlias) { alias = nuevoAlias; }
void Cuenta::setEstado(EstadoCuenta nuevoEstado) { estado = nuevoEstado; }
void Cuenta::setEsPrincipal(bool principal) { esPrincipal = principal; }

void Cuenta::registrarMovimiento(TipoMovimiento tipo, double monto, const std::string& concepto,
                                 const std::string& canal, const std::string& ref,
                                 const std::string& destino, EstadoMovimiento estadoMov) {
    movimientos.emplace_back(siguienteIdMov++, tipo, monto, concepto, canal, ref, destino, estadoMov);
}

bool Cuenta::depositar(double monto, const std::string& concepto, const std::string& canal,
                       const std::string& ref, const std::string& origen, bool enCanje) {
    if (estado != EstadoCuenta::ACTIVA || monto <= 0) {
        registrarMovimiento(TipoMovimiento::CREDITO, monto, concepto, canal, ref, origen, EstadoMovimiento::RECHAZADA);
        return false;
    }
    if (enCanje) {
        saldoBloqueado += monto;
        registrarMovimiento(TipoMovimiento::CREDITO, monto, concepto, canal, ref, origen, EstadoMovimiento::EN_CANJE);
    } else {
        saldoDisponible += monto;
        registrarMovimiento(TipoMovimiento::CREDITO, monto, concepto, canal, ref, origen, EstadoMovimiento::APLICADA);
    }
    return true;
}

int Cuenta::aplicarCanjesPendientes() {
    int aplicados = 0;
    for (auto& m : movimientos) {
        if (m.getEstado() == EstadoMovimiento::EN_CANJE && m.getTipo() == TipoMovimiento::CREDITO) {
            if (saldoBloqueado >= m.getMonto()) {
                saldoBloqueado -= m.getMonto();
                saldoDisponible += m.getMonto();
                m.setEstado(EstadoMovimiento::APLICADA);
                aplicados++;
            }
        }
    }
    return aplicados;
}

void Cuenta::mostrarSaldos() const {
    std::cout << "\nCuenta: " << numeroCuenta << " (" << getTipoCuenta() << ") - " << alias << "\n"
              << std::fixed << std::setprecision(2)
              << "  Saldo Disponible : $" << saldoDisponible << "\n"
              << "  Saldo en Canje   : $" << saldoBloqueado << "\n"
              << "  Saldo Contable   : $" << getSaldoContable() << "\n"
              << "  Estado           : " << getEstadoString() << "\n";
}

void Cuenta::mostrarHistorial(const std::string& filtroTipo, double minMonto,
                              const std::string& buscarConcepto, const std::string& filtroFecha) const {
    std::cout << "\n--- HISTORIAL DE MOVIMIENTOS (" << numeroCuenta << ") ---\n";
    int mostrados = 0;
    std::string buscarLow = aMinusculas(buscarConcepto);
    for (const auto& m : movimientos) {
        if (!filtroTipo.empty() && tipoMovimientoToString(m.getTipo()) != filtroTipo) continue;
        if (minMonto >= 0 && m.getMonto() < minMonto) continue;
        if (!buscarConcepto.empty() && aMinusculas(m.getConcepto()).find(buscarLow) == std::string::npos) continue;
        if (!filtroFecha.empty() && m.getFechaHora().substr(0, 10) != filtroFecha) continue;
        m.mostrarResumen();
        mostrados++;
    }
    if (mostrados == 0) {
        std::cout << "No se encontraron movimientos con los criterios indicados.\n";
    }
}

bool Cuenta::mostrarDetalleMovimiento(int idMov) const {
    for (const auto& m : movimientos) {
        if (m.getId() == idMov) {
            m.mostrarDetalle();
            return true;
        }
    }
    return false;
}

bool Cuenta::exportarExtractoTXT(const std::string& rutaArchivo) const {
    std::ofstream out(rutaArchivo);
    if (!out.is_open()) return false;
    out << "=====================================================\n";
    out << "              EXTRACTO BANCARIO MENSUAL              \n";
    out << "=====================================================\n";
    out << "Titular        : " << titularNombre << "\n";
    out << "Numero Cuenta  : " << numeroCuenta << "\n";
    out << "Tipo           : " << getTipoCuenta() << "\n";
    out << "Alias          : " << alias << "\n";
    out << "Estado         : " << getEstadoString() << "\n";
    out << "Fecha Emision  : " << obtenerFechaHoraActual() << "\n";
    out << std::fixed << std::setprecision(2);
    out << "Saldo Dispon.  : $" << saldoDisponible << "\n";
    out << "Saldo Canje    : $" << saldoBloqueado << "\n";
    out << "Saldo Contable : $" << getSaldoContable() << "\n";
    out << "-----------------------------------------------------\n";
    out << "MOVIMIENTOS:\n";
    for (const auto& m : movimientos) {
        out << "[" << m.getId() << "] " << m.getFechaHora()
            << " | " << tipoMovimientoToString(m.getTipo())
            << " | $" << m.getMonto()
            << " | " << estadoMovimientoToString(m.getEstado())
            << " | " << m.getConcepto() << "\n";
    }
    out << "=====================================================\n";
    out.close();
    return true;
}

bool Cuenta::exportarExtractoCSV(const std::string& rutaArchivo) const {
    std::ofstream out(rutaArchivo);
    if (!out.is_open()) return false;
    out << "ID,FechaHora,Tipo,Monto,Concepto,Canal,Referencia,Destinatario,Estado\n";
    for (const auto& m : movimientos) {
        out << m.toCSV() << "\n";
    }
    out.close();
    return true;
}

bool Cuenta::exportarCertificadoTXT(const std::string& rutaArchivo, const std::string& tipoCert) const {
    std::ofstream out(rutaArchivo);
    if (!out.is_open()) return false;
    out << "=====================================================\n";
    out << "           CERTIFICADO BANCARIO (" << tipoCert << ")\n";
    out << "=====================================================\n";
    out << "Fecha de expedicion: " << obtenerFechaHoraActual() << "\n\n";
    out << "La entidad bancaria certifica que " << titularNombre << "\n";
    out << "es titular de la cuenta " << getTipoCuenta() << " No. " << numeroCuenta << "\n";
    out << "con estado actual: " << getEstadoString() << ".\n";
    if (tipoCert == "TRIBUTARIO") {
        out << std::fixed << std::setprecision(2);
        out << "Saldo contable reportado a la fecha: $" << getSaldoContable() << "\n";
    }
    out << "\nDocumento generado por consola (simulacion academica).\n";
    out << "=====================================================\n";
    out.close();
    return true;
}

void Cuenta::mostrarResumenProducto() const {
    std::cout << "No. " << numeroCuenta
              << " | " << getTipoCuenta()
              << " | Alias: " << alias
              << " | Estado: " << getEstadoString()
              << (esPrincipal ? " [PRINCIPAL]" : "")
              << std::fixed << std::setprecision(2)
              << " | Disp: $" << saldoDisponible << "\n";
}
