#ifndef BOLSILLO_HPP
#define BOLSILLO_HPP

#include <string>

class Bolsillo {
private:
    int id;
    std::string nombre;
    double saldo;
    double meta;
    bool retiroBloqueado;

public:
    Bolsillo(int id, const std::string& nombre, double meta, bool retiroBloqueado);
    ~Bolsillo() = default;

    int getId() const;
    std::string getNombre() const;
    double getSaldo() const;
    double getMeta() const;
    bool estaBloqueado() const;

    void depositar(double monto);
    bool retirar(double monto);
    void cambiarBloqueo(bool bloquear);
    void mostrar() const;
};

#endif
