#ifndef CUENTA_HPP
#define CUENTA_HPP

#include <string>
#include <vector>
#include "Movimiento.hpp"
#include "TarjetaDebito.hpp"

enum class EstadoCuenta {
    ACTIVA,
    BLOQUEADA,
    CERRADA
};

class Cuenta {
protected:
    std::string numeroCuenta;
    std::string titularNombre;
    std::string alias;
    double saldoDisponible;
    double saldoBloqueado; // En canje / retenido
    EstadoCuenta estado;
    bool esPrincipal;
    int siguienteIdMov;
    std::vector<Movimiento> movimientos;
    TarjetaDebito tarjeta;

public:
    Cuenta(const std::string& numero, const std::string& titular, double saldoInicial = 0.0);
    virtual ~Cuenta() = default;

    std::string getNumeroCuenta() const;
    std::string getTitularNombre() const;
    std::string getAlias() const;
    double getSaldoDisponible() const;
    double getSaldoBloqueado() const;
    double getSaldoContable() const;
    EstadoCuenta getEstado() const;
    std::string getEstadoString() const;
    bool getEsPrincipal() const;
    TarjetaDebito& getTarjeta();
    const std::vector<Movimiento>& getMovimientos() const;

    void setAlias(const std::string& nuevoAlias);
    void setEstado(EstadoCuenta nuevoEstado);
    void setEsPrincipal(bool principal);

    virtual std::string getTipoCuenta() const = 0;
    virtual bool puedeRetirar(double monto) const = 0;
    virtual bool retirar(double monto, const std::string& concepto, const std::string& canal,
                         const std::string& ref, const std::string& destino) = 0;
    virtual bool depositar(double monto, const std::string& concepto, const std::string& canal,
                           const std::string& ref, const std::string& origen, bool enCanje = false);

    void registrarMovimiento(TipoMovimiento tipo, double monto, const std::string& concepto,
                             const std::string& canal, const std::string& ref,
                             const std::string& destino, EstadoMovimiento estadoMov);
    int aplicarCanjesPendientes();

    void mostrarSaldos() const;
    void mostrarHistorial(const std::string& filtroTipo = "", double minMonto = -1.0,
                          const std::string& buscarConcepto = "", const std::string& filtroFecha = "") const;
    bool mostrarDetalleMovimiento(int idMov) const;
    bool exportarExtractoTXT(const std::string& rutaArchivo) const;
    bool exportarExtractoCSV(const std::string& rutaArchivo) const;
    bool exportarCertificadoTXT(const std::string& rutaArchivo, const std::string& tipoCert) const;
    virtual void mostrarResumenProducto() const;
};

#endif
