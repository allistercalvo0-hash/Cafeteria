#pragma once
#include <iostream>
#include "Pedido.h"
using namespace std;

struct NodoLista {
    Pedido dato;
    NodoLista* siguiente;
};

class ListaProcesados {
private:
    NodoLista* cabeza;
    int tamano;

public:
    ListaProcesados() : cabeza(nullptr), tamano(0) {}

    ~ListaProcesados() {
        while (cabeza != nullptr) {
            NodoLista* temp = cabeza;
            cabeza = cabeza->siguiente;
            delete temp;
        }
    }

    ListaProcesados(const ListaProcesados&) = delete;
    ListaProcesados& operator=(const ListaProcesados&) = delete;

    bool estaVacia() const { return cabeza == nullptr; }
    int obtenerTamano() const { return tamano; }

    // Agrega al final de la lista
    void agregar(const Pedido& p) {
        NodoLista* nuevo = new NodoLista{ p, nullptr };
        if (cabeza == nullptr) {
            cabeza = nuevo;
        }
        else {
            NodoLista* actual = cabeza;
            while (actual->siguiente != nullptr) {
                actual = actual->siguiente;
            }
            actual->siguiente = nuevo;
        }
        tamano++;
    }

    void mostrar() const {
        NodoLista* actual = cabeza;
        while (actual != nullptr) {
            mostrarPedido(actual->dato);
            actual = actual->siguiente;
        }
    }

    bool buscar(int numero, Pedido& resultado) const {
        NodoLista* actual = cabeza;
        while (actual != nullptr) {
            if (actual->dato.numero == numero) {
                resultado = actual->dato;
                return true;
            }
            actual = actual->siguiente;
        }
        return false;
    }

    // Elimina modificando los enlaces
    bool eliminar(int numero) {
        NodoLista* actual = cabeza;
        NodoLista* anterior = nullptr;

        while (actual != nullptr && actual->dato.numero != numero) {
            anterior = actual;
            actual = actual->siguiente;
        }

        if (actual == nullptr) return false;   // no existe

        if (anterior == nullptr) {
            cabeza = actual->siguiente;        // era el primero
        }
        else {
            anterior->siguiente = actual->siguiente;   // el anterior salta al siguiente
        }

        delete actual;
        tamano--;
        return true;
    }
};
