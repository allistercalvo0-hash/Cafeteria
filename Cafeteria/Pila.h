#pragma once
#include <iostream>
#include <string>
using namespace std;

// Nodo de la pila: guarda el texto de la operacion y apunta al nodo de abajo
struct NodoPila {
    string dato;
    NodoPila* siguiente;
};

// Pila implementada con nodos enlazados (LIFO: la ultima operacion sale primero)
class PilaHistorial {
private:
    NodoPila* cima;   // nodo que esta arriba de la pila

public:
    PilaHistorial() : cima(nullptr) {}

    // Libera todos los nodos de la pila
    ~PilaHistorial() {
        while (cima != nullptr) {
            NodoPila* temp = cima;
            cima = cima->siguiente;
            delete temp;
        }
    }

    // La pila no se puede copiar (evita que dos objetos compartan los mismos nodos)
    PilaHistorial(const PilaHistorial&) = delete;
    PilaHistorial& operator=(const PilaHistorial&) = delete;

    bool estaVacia() const { return cima == nullptr; }

    // Agrega una operacion en la cima. Complejidad: O(1)
    void apilar(const string& operacion) {
        NodoPila* nuevo = new NodoPila{ operacion, cima };
        cima = nuevo;
    }

    // Saca la operacion de la cima y la devuelve en 'operacion'.
    // Retorna false si la pila esta vacia. Complejidad: O(1)
    bool desapilar(string& operacion) {
        if (estaVacia()) return false;
        NodoPila* temp = cima;
        operacion = temp->dato;
        cima = cima->siguiente;
        delete temp;
        return true;
    }

    // Devuelve la operacion de la cima sin sacarla.
    // Retorna false si la pila esta vacia. Complejidad: O(1)
    bool verCima(string& operacion) const {
        if (estaVacia()) return false;
        operacion = cima->dato;
        return true;
    }

    // Muestra el historial de la cima hacia abajo (la mas reciente primero). O(n)
    void mostrar() const {
        NodoPila* actual = cima;
        int i = 1;
        while (actual != nullptr) {
            cout << i << ". " << actual->dato << endl;
            actual = actual->siguiente;
            i++;
        }
    }
};