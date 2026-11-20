#pragma once
#include <iostream>
#include <string>
#include "Pedido.h"
using namespace std;

class ArregloPedidos {
private:
    Pedido* datos;
    int cantidad;
    int capacidad;

    void redimensionar() {
        int nuevaCapacidad = capacidad * 2;
        Pedido* nuevo = new Pedido[nuevaCapacidad];
        for (int i = 0; i < cantidad; i++) {
            nuevo[i] = datos[i];
        }
        delete[] datos;
        datos = nuevo;
        capacidad = nuevaCapacidad;
    }

public:
    ArregloPedidos() : cantidad(0), capacidad(4) {
        datos = new Pedido[capacidad];
    }

    ~ArregloPedidos() { delete[] datos; }

    ArregloPedidos(const ArregloPedidos&) = delete;
    ArregloPedidos& operator=(const ArregloPedidos&) = delete;

    int obtenerCantidad() const { return cantidad; }

    void agregar(const Pedido& p) {
        if (cantidad == capacidad) redimensionar();
        datos[cantidad] = p;
        cantidad++;
    }

    bool buscar(int numero, Pedido& resultado) const {
        for (int i = 0; i < cantidad; i++) {
            if (datos[i].numero == numero) {
                resultado = datos[i];
                return true;
            }
        }
        return false;
    }

    bool actualizarEstado(int numero, const string& nuevoEstado) {
        for (int i = 0; i < cantidad; i++) {
            if (datos[i].numero == numero) {
                datos[i].estado = nuevoEstado;
                return true;
            }
        }
        return false;
    }

    void mostrar() const {
        for (int i = 0; i < cantidad; i++) {
            mostrarPedido(datos[i]);
        }
    }
};
