#pragma once
#include <iostream>
#include <string>
using namespace std;

struct NodoPila {
    string dato;
    NodoPila* siguiente;
};

class PilaHistorial {
private:

    NodoPila* cima;

public:
    PilaHistorial() : cima(nullptr) {}

   
    ~PilaHistorial() {
        while (cima != nullptr) {
            NodoPila* temp = cima;
            cima = cima->siguiente;
            delete temp;
        }
    }

    PilaHistorial(const PilaHistorial&) = delete;
    PilaHistorial& operator=(const PilaHistorial&) = delete;

    bool estaVacia() const { return cima == nullptr; }

    void apilar(const string& operacion) {
        NodoPila* nuevo = new NodoPila{ operacion, cima };
        cima = nuevo;
    }

    bool desapilar(string& operacion) {
        if (estaVacia()) return false;
        NodoPila* temp = cima;
        operacion = temp->dato;
        cima = cima->siguiente;
        delete temp;
        return true;
    }

    bool verCima(string& operacion) const {
        if (estaVacia()) return false;
        operacion = cima->dato;
        return true;
    }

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