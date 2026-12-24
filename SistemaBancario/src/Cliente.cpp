#include "Cliente.hpp"
#include <iostream>
#include <algorithm>

Cliente::Cliente(const std::string& username, const std::string& password,
                 const std::string& nombreCompleto, const std::string& documento,
                 const std::string& correo, const std::string& telefono)
    : Usuario(username, password, nombreCompleto),
      documento(documento),
      correo(correo),
      telefono(telefono),
      nextDestId(1),
      nextProgId(1),
      nextDomId(1),
      alertaSMS(true),
      alertaCorreo(true),
      alertaPush(false),
      umbralAlerta(100000.0) {
    dispositivos.push_back({"DISP-01", "Consola Local Principal", true, false});
    dispositivos.push_back({"DISP-02", "App Movil (Simulada)", true, false});
}

std::string Cliente::getRol() const { return "CLIENTE"; }
std::string Cliente::getDocumento() const { return documento; }
std::string Cliente::getCorreo() const { return correo; }
std::string Cliente::getTelefono() const { return telefono; }

void Cliente::agregarCuenta(const std::shared_ptr<Cuenta>& cuenta) {
    if (cuentas.empty()) cuenta->setEsPrincipal(true);
    cuentas.push_back(cuenta);
}

std::vector<std::shared_ptr<Cuenta>>& Cliente::getCuentas() { return cuentas; }

std::shared_ptr<Cuenta> Cliente::buscarCuenta(const std::string& numeroCuenta) {
    for (auto& c : cuentas) {
        if (c->getNumeroCuenta() == numeroCuenta) return c;
    }
    return nullptr;
}

void Cliente::agregarDestinatario(const std::string& alias, const std::string& titular,
                                  const std::string& banco, const std::string& numeroCuenta, bool esMismoBanco) {
    destinatarios.push_back({nextDestId++, alias, titular, banco, numeroCuenta, esMismoBanco});
}

bool Cliente::eliminarDestinatario(int id) {
    auto it = std::remove_if(destinatarios.begin(), destinatarios.end(),
                             [id](const Destinatario& d){ return d.id == id; });
    if (it == destinatarios.end()) return false;
    destinatarios.erase(it, destinatarios.end());
    return true;
}

const std::vector<Destinatario>& Cliente::getDestinatarios() const { return destinatarios; }

void Cliente::agregarProgramada(const std::string& origen, const std::string& destino, double monto,
                                const std::string& frecuencia, const std::string& fecha) {
    programadas.push_back({nextProgId++, origen, destino, monto, frecuencia, fecha, true});
}

bool Cliente::cancelarProgramada(int id) {
    for (auto& p : programadas) {
        if (p.id == id && p.activa) {
            p.activa = false;
            return true;
        }
    }
    return false;
}

const std::vector<TransferenciaProgramada>& Cliente::getProgramadas() const { return programadas; }

void Cliente::agregarDomiciliacion(const std::string& origen, const std::string& convenio,
                                   const std::string& referencia, double tope, int dia) {
    domiciliaciones.push_back({nextDomId++, origen, convenio, referencia, tope, dia, true});
}

const std::vector<Domiciliacion>& Cliente::getDomiciliaciones() const { return domiciliaciones; }

void Cliente::configurarAlertas(bool sms, bool correo, bool push, double umbral) {
    alertaSMS = sms;
    alertaCorreo = correo;
    alertaPush = push;
    umbralAlerta = umbral;
}

void Cliente::notificar(const std::string& evento, double monto) const {
    if (monto > 0 && monto < umbralAlerta) return;
    if (alertaSMS) std::cout << "[ALERTA SMS -> " << telefono << "] " << evento << "\n";
    if (alertaCorreo) std::cout << "[ALERTA EMAIL -> " << correo << "] " << evento << "\n";
    if (alertaPush) std::cout << "[ALERTA PUSH] " << evento << "\n";
}

std::vector<DispositivoSesion>& Cliente::getDispositivos() { return dispositivos; }

void Cliente::cerrarSesionRemota(const std::string& idDisp) {
    for (auto& d : dispositivos) {
        if (d.id == idDisp) d.activo = false;
    }
}

void Cliente::enrolarBiometria(const std::string& idDisp) {
    for (auto& d : dispositivos) {
        if (d.id == idDisp) d.biometriaEnrolada = true;
    }
}
