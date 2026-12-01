#pragma once
#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

struct Producto {
    int codigo;
    string nombre;
    string categoria;
    double precio;
    bool disponible;
};

inline void mostrarProducto(const Producto& p) {
    cout << fixed << setprecision(0)
        << "Codigo: " << p.codigo
        << " | " << p.nombre
        << " | " << p.categoria
        << " | CRC " << p.precio
        << " | " << (p.disponible ? "Disponible" : "No disponible") << endl;
}