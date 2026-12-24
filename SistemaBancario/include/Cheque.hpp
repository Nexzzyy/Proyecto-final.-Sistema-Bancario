#ifndef CHEQUE_HPP
#define CHEQUE_HPP

#include <string>

enum class EstadoCheque {
    EN_CANJE,
    PAGADO,
    ANULADO
};

class Cheque {
private:
    int numero;
    std::string beneficiario;
    double monto;
    EstadoCheque estado;

public:
    Cheque(int numero, const std::string& beneficiario, double monto, EstadoCheque estado = EstadoCheque::EN_CANJE);
    ~Cheque() = default;

    int getNumero() const;
    std::string getBeneficiario() const;
    double getMonto() const;
    EstadoCheque getEstado() const;
    std::string getEstadoString() const;

    void setEstado(EstadoCheque e);
    void mostrar() const;
};

#endif
