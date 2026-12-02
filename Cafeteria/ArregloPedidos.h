#pragma once
#include <iostream>
#include <string>
#include "Pedido.h"
using namespace std;


class ArregloPedidos {
private:
    Pedido* datos;     // arreglo reservado con new
    int cantidad;      // cuantos pedidos hay guardados
    int capacidad;     // cuantos caben antes de crecer

    // Crea un arreglo del doble de tamano, copia los pedidos y libera el anterior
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

    // El arreglo no se puede copiar (evitaria liberar la misma memoria dos veces)
    ArregloPedidos(const ArregloPedidos&) = delete;
    ArregloPedidos& operator=(const ArregloPedidos&) = delete;

    int obtenerCantidad() const { return cantidad; }

    // Agrega un pedido al final; si esta lleno, primero crece. O(1) casi siempre
    void agregar(const Pedido& p) {
        if (cantidad == capacidad) redimensionar();
        datos[cantidad] = p;
        cantidad++;
    }

    // Busca un pedido por numero (busqueda secuencial). O(n)
    bool buscar(int numero, Pedido& resultado) const {
        for (int i = 0; i < cantidad; i++) {
            if (datos[i].numero == numero) {
                resultado = datos[i];
                return true;
            }
        }
        return false;
    }

    // Cambia el estado de un pedido (Pendiente, Entregado o Cancelado). O(n)
    bool actualizarEstado(int numero, const string& nuevoEstado) {
        for (int i = 0; i < cantidad; i++) {
            if (datos[i].numero == numero) {
                datos[i].estado = nuevoEstado;
                return true;
            }
        }
        return false;
    }

    // Muestra todos los pedidos en el orden en que se registraron. O(n)
    void mostrar() const {
        for (int i = 0; i < cantidad; i++) {
            mostrarPedido(datos[i]);
        }
    }
};