#include "Bolsillo.hpp"
#include <iostream>
#include <iomanip>

Bolsillo::Bolsillo(int id, const std::string& nombre, double meta, bool retiroBloqueado)
    : id(id), nombre(nombre), saldo(0.0), meta(meta), retiroBloqueado(retiroBloqueado) {}

int Bolsillo::getId() const { return id; }
std::string Bolsillo::getNombre() const { return nombre; }
double Bolsillo::getSaldo() const { return saldo; }
double Bolsillo::getMeta() const { return meta; }
bool Bolsillo::estaBloqueado() const { return retiroBloqueado; }

void Bolsillo::depositar(double monto) {
    if (monto > 0) saldo += monto;
}

bool Bolsillo::retirar(double monto) {
    if (retiroBloqueado || monto <= 0 || monto > saldo) return false;
    saldo -= monto;
    return true;
}

void Bolsillo::cambiarBloqueo(bool bloquear) {
    retiroBloqueado = bloquear;
}

void Bolsillo::mostrar() const {
    std::cout << "[" << id << "] " << nombre
              << std::fixed << std::setprecision(2)
              << " | Saldo: $" << saldo
              << " | Meta: $" << meta
              << " | Retiro bloqueado: " << (retiroBloqueado ? "SI" : "NO") << "\n";
}
