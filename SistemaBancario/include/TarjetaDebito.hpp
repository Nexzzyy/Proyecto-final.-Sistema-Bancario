#ifndef TARJETADEBITO_HPP
#define TARJETADEBITO_HPP

#include <string>

enum class EstadoTarjeta {
    ACTIVA,
    CONGELADA,
    BLOQUEADA_DEFINITIVA
};

class TarjetaDebito {
private:
    std::string numeroTarjeta;
    EstadoTarjeta estado;
    bool comprasInternacionales;
    bool ecommerce;
    bool contactless;
    double topeRetiroDiario;
    double topeCompraDiario;
    double topeTransferenciaDiario;
    int maxTransaccionesDiarias;
    std::string pin;
    bool pinAsignado;
    std::string ultimoOTP;

public:
    explicit TarjetaDebito(const std::string& numero);
    ~TarjetaDebito() = default;

    std::string getNumeroEnmascarado() const;
    EstadoTarjeta getEstado() const;
    std::string getEstadoString() const;

    void congelar();
    void descongelar();
    void bloquearDefinitivo();

    void configurarUsos(bool intl, bool ecom, bool ctless);
    void configurarTopes(double retiro, double compra, double transf, int maxTx);

    bool asignarOCambiarPIN(const std::string& pinActual, const std::string& nuevoPin);
    bool validarPIN(const std::string& intento) const;
    bool tienePinAsignado() const;

    std::string generarOTP();
    void mostrarResumen() const;
};

#endif
