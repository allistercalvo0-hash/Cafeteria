#pragma once
#include <iostream>
#include "Pedido.h"
using namespace std;

// Nodo de la lista: guarda un pedido y apunta al siguiente nodo
struct NodoLista {
    Pedido dato;
    NodoLista* siguiente;
};

// Lista enlazada simple de pedidos procesados. Solo guarda 'cabeza' (el primer nodo).
class ListaProcesados {
private:
    NodoLista* cabeza;
    int tamano;

public:
    ListaProcesados() : cabeza(nullptr), tamano(0) {}

    // Recorre la lista liberando cada nodo
    ~ListaProcesados() {
        while (cabeza != nullptr) {
            NodoLista* temp = cabeza;
            cabeza = cabeza->siguiente;
            delete temp;
        }
    }

    // La lista no se puede copiar (evita que dos objetos compartan los mismos nodos)
    ListaProcesados(const ListaProcesados&) = delete;
    ListaProcesados& operator=(const ListaProcesados&) = delete;

    bool estaVacia() const { return cabeza == nullptr; }
    int obtenerTamano() const { return tamano; }

    // Agrega un pedido al final de la lista. Recorre hasta el ultimo nodo: O(n)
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

    // Muestra todos los pedidos procesados en el orden en que se agregaron. O(n)
    void mostrar() const {
        NodoLista* actual = cabeza;
        while (actual != nullptr) {
            mostrarPedido(actual->dato);
            actual = actual->siguiente;
        }
    }

    // Busca un pedido por numero y lo devuelve en 'resultado'. Retorna false si no esta. O(n)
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

    // Elimina un pedido por numero modificando los enlaces. O(n)
    bool eliminar(int numero) {
        NodoLista* actual = cabeza;
        NodoLista* anterior = nullptr;

        // Busca el nodo guardando tambien el anterior
        while (actual != nullptr && actual->dato.numero != numero) {
            anterior = actual;
            actual = actual->siguiente;
        }

        if (actual == nullptr) return false;   // no existe

        if (anterior == nullptr) {
            cabeza = actual->siguiente;        // era el primero: la cabeza avanza
        }
        else {
            anterior->siguiente = actual->siguiente;   // el anterior salta al siguiente
        }

        delete actual;   // se libera el nodo ya desconectado
        tamano--;
        return true;
    }};