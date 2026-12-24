#ifndef MOVIMIENTO_HPP
#define MOVIMIENTO_HPP

#include <string>

enum class EstadoMovimiento {
    APLICADA,
    PROGRAMADA,
    EN_CANJE,
    RECHAZADA
};

enum class TipoMovimiento {
    DEBITO,
    CREDITO
};

std::string estadoMovimientoToString(EstadoMovimiento e);
std::string tipoMovimientoToString(TipoMovimiento t);

class Movimiento {
private:
    int id;
    std::string fechaHora;
    TipoMovimiento tipo;
    double monto;
    std::string concepto;
    std::string canal;
    std::string referencia;
    std::string destinatario;
    EstadoMovimiento estado;

public:
    Movimiento(int id, TipoMovimiento tipo, double monto, const std::string& concepto,
               const std::string& canal, const std::string& referencia,
               const std::string& destinatario, EstadoMovimiento estado,
               const std::string& fechaHora = "");
    ~Movimiento() = default;

    int getId() const;
    std::string getFechaHora() const;
    TipoMovimiento getTipo() const;
    double getMonto() const;
    std::string getConcepto() const;
    std::string getCanal() const;
    std::string getReferencia() const;
    std::string getDestinatario() const;
    EstadoMovimiento getEstado() const;

    void setEstado(EstadoMovimiento nuevoEstado);
    void mostrarResumen() const;
    void mostrarDetalle() const;
    std::string toCSV() const;
};

#endif
