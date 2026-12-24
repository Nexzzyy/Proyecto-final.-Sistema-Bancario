#ifndef CLIENTE_HPP
#define CLIENTE_HPP

#include "Usuario.hpp"
#include "Cuenta.hpp"
#include "ModelosAux.hpp"
#include <vector>
#include <memory>

class Cliente : public Usuario {
private:
    std::string documento;
    std::string correo;
    std::string telefono;
    std::vector<std::shared_ptr<Cuenta>> cuentas;
    std::vector<Destinatario> destinatarios;
    std::vector<TransferenciaProgramada> programadas;
    std::vector<Domiciliacion> domiciliaciones;
    std::vector<DispositivoSesion> dispositivos;
    int nextDestId;
    int nextProgId;
    int nextDomId;

    bool alertaSMS;
    bool alertaCorreo;
    bool alertaPush;
    double umbralAlerta;

public:
    Cliente(const std::string& username, const std::string& password,
            const std::string& nombreCompleto, const std::string& documento,
            const std::string& correo, const std::string& telefono);
    ~Cliente() override = default;

    std::string getRol() const override;
    std::string getDocumento() const;
    std::string getCorreo() const;
    std::string getTelefono() const;

    void agregarCuenta(const std::shared_ptr<Cuenta>& cuenta);
    std::vector<std::shared_ptr<Cuenta>>& getCuentas();
    std::shared_ptr<Cuenta> buscarCuenta(const std::string& numeroCuenta);

    void agregarDestinatario(const std::string& alias, const std::string& titular,
                             const std::string& banco, const std::string& numeroCuenta, bool esMismoBanco);
    bool eliminarDestinatario(int id);
    const std::vector<Destinatario>& getDestinatarios() const;

    void agregarProgramada(const std::string& origen, const std::string& destino, double monto,
                           const std::string& frecuencia, const std::string& fecha);
    bool cancelarProgramada(int id);
    const std::vector<TransferenciaProgramada>& getProgramadas() const;

    void agregarDomiciliacion(const std::string& origen, const std::string& convenio,
                              const std::string& referencia, double tope, int dia);
    const std::vector<Domiciliacion>& getDomiciliaciones() const;

    void configurarAlertas(bool sms, bool correo, bool push, double umbral);
    void notificar(const std::string& evento, double monto = 0.0) const;

    std::vector<DispositivoSesion>& getDispositivos();
    void cerrarSesionRemota(const std::string& idDisp);
    void enrolarBiometria(const std::string& idDisp);
};

#endif
