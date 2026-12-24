#ifndef MODELOSAUX_HPP
#define MODELOSAUX_HPP

#include <string>

struct Destinatario {
    int id;
    std::string alias;
    std::string titular;
    std::string banco;
    std::string numeroCuenta;
    bool esMismoBanco;
};

struct TransferenciaProgramada {
    int id;
    std::string cuentaOrigen;
    std::string cuentaDestino;
    double monto;
    std::string frecuencia; // UNICA, QUINCENAL, MENSUAL
    std::string fechaProgramada;
    bool activa;
};

struct ConvenioPago {
    int id;
    std::string categoria; // SERVICIO, OBLIGACION, IMPUESTO, COMERCIO
    std::string nombre;
    std::string referencia;
    double valorSugerido;
};

struct Domiciliacion {
    int id;
    std::string cuentaOrigen;
    std::string convenioNombre;
    std::string referencia;
    double topeMaximo;
    int diaVencimiento;
    bool activa;
};

struct PQR {
    int id;
    std::string usuarioCliente;
    std::string tipo; // Peticion, Queja, Reclamo, Disputa
    std::string descripcion;
    std::string estado; // ABIERTA, EN_PROCESO, RESUELTA
    std::string respuesta;
    std::string fecha;
};

struct DispositivoSesion {
    std::string id;
    std::string nombre;
    bool activo;
    bool biometriaEnrolada;
};

#endif
