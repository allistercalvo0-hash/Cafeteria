#pragma once
#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

struct Pedido {
    int numero;
    string cliente;
    int codigoProducto;
    string nombreProducto;
    int cantidad;
    double precioUnitario;
    double total;
    string estado;
};

inline void mostrarPedido(const Pedido& p) {
    cout << fixed << setprecision(0)
        << "Pedido #" << p.numero
        << " | Cliente: " << p.cliente
        << " | " << p.cantidad << " x " << p.nombreProducto
        << " (CRC " << p.precioUnitario << ")"
        << " | Total: CRC " << p.total
        << " | Estado: " << p.estado << endl;
}