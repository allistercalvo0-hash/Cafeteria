#pragma once
#include <iostream>
#include "Producto.h"
using namespace std;

struct NodoArbol {
    Producto dato;
    NodoArbol* izquierdo;
    NodoArbol* derecho;
};

class ArbolProductos {
private:
    NodoArbol* raiz;

    NodoArbol* insertarRec(NodoArbol* nodo, const Producto& p) {
        if (nodo == nullptr) {
            return new NodoArbol{ p, nullptr, nullptr };
        }
        if (p.codigo < nodo->dato.codigo) {
            nodo->izquierdo = insertarRec(nodo->izquierdo, p);
        }
        else if (p.codigo > nodo->dato.codigo) {
            nodo->derecho = insertarRec(nodo->derecho, p);
        }
        return nodo;   // si el codigo ya existe, no se inserta
    }

    void inordenRec(NodoArbol* nodo) const {
        if (nodo == nullptr) return;
        inordenRec(nodo->izquierdo);
        mostrarProducto(nodo->dato);
        inordenRec(nodo->derecho);
    }

    void preordenRec(NodoArbol* nodo) const {
        if (nodo == nullptr) return;
        mostrarProducto(nodo->dato);
        preordenRec(nodo->izquierdo);
        preordenRec(nodo->derecho);
    }

    void postordenRec(NodoArbol* nodo) const {
        if (nodo == nullptr) return;
        postordenRec(nodo->izquierdo);
        postordenRec(nodo->derecho);
        mostrarProducto(nodo->dato);
    }

    void destruirRec(NodoArbol* nodo) {
        if (nodo == nullptr) return;
        destruirRec(nodo->izquierdo);
        destruirRec(nodo->derecho);
        delete nodo;
    }

public:
    ArbolProductos() : raiz(nullptr) {}
    ~ArbolProductos() { destruirRec(raiz); }

    ArbolProductos(const ArbolProductos&) = delete;
    ArbolProductos& operator=(const ArbolProductos&) = delete;

    bool estaVacio() const { return raiz == nullptr; }

    void insertar(const Producto& p) { raiz = insertarRec(raiz, p); }

    bool buscar(int codigo, Producto& resultado) const {
        NodoArbol* actual = raiz;
        while (actual != nullptr) {
            if (codigo == actual->dato.codigo) {
                resultado = actual->dato;
                return true;
            }
            if (codigo < actual->dato.codigo) actual = actual->izquierdo;
            else actual = actual->derecho;
        }
        return false;
    }

    void inorden() const { inordenRec(raiz); }
    void preorden() const { preordenRec(raiz); }
    void postorden() const { postordenRec(raiz); }
};