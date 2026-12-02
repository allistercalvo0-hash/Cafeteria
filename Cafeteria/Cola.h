#pragma once
#include <iostream>
#include "Pedido.h"
using namespace std;


struct NodoCola {
    Pedido dato;
    NodoCola* siguiente;
};

class ColaPedidos {
private:
    NodoCola* frente;
    NodoCola* ultimo;
    int tamano;

public:
    ColaPedidos() : frente(nullptr), ultimo(nullptr), tamano(0) {}

    
    ~ColaPedidos() {
        Pedido temp;
        while (desencolar(temp)) {}
    }

    
    ColaPedidos(const ColaPedidos&) = delete;
    ColaPedidos& operator=(const ColaPedidos&) = delete;

    bool estaVacia() const { return frente == nullptr; }
    int obtenerTamano() const { return tamano; }

    
    void encolar(const Pedido& p) {
        NodoCola* nuevo = new NodoCola{ p, nullptr };
        if (estaVacia()) {
            frente = nuevo;     
            ultimo = nuevo;
        }
        else {
            ultimo->siguiente = nuevo;   
            ultimo = nuevo;
        }
        tamano++;
    }

    bool desencolar(Pedido& p) {
        if (estaVacia()) return false;
        NodoCola* temp = frente;
        p = temp->dato;
        frente = frente->siguiente;
        if (frente == nullptr) ultimo = nullptr;   
        delete temp;
        tamano--;
        return true;
    }

    bool verFrente(Pedido& p) const {
        if (estaVacia()) return false;
        p = frente->dato;
        return true;
    }

    bool eliminarPorNumero(int numero, Pedido& eliminado) {
        NodoCola* actual = frente;
        NodoCola* anterior = nullptr;

        while (actual != nullptr && actual->dato.numero != numero) {
            anterior = actual;
            actual = actual->siguiente;
        }

        if (actual == nullptr) return false;   

        eliminado = actual->dato;

        if (anterior == nullptr) {
            frente = actual->siguiente;        
        }
        else {
            anterior->siguiente = actual->siguiente;   
        }
        if (actual == ultimo) {
            ultimo = anterior;                 
        }

        delete actual;
        tamano--;
        return true;
    }

    void mostrar() const {
        NodoCola* actual = frente;
        int posicion = 1;
        while (actual != nullptr) {
            cout << posicion << ". ";
            mostrarPedido(actual->dato);
            actual = actual->siguiente;
            posicion++;
        }
    }
};