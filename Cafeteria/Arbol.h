#pragma once
#include <iostream>
#include "Producto.h"
using namespace std;

// Nodo del arbol: guarda un producto y apunta a sus hijos izquierdo y derecho
struct NodoArbol {
    Producto dato;
    NodoArbol* izquierdo;   // productos con codigo menor
    NodoArbol* derecho;     // productos con codigo mayor
};

// Arbol binario de busqueda (BST) de productos, organizado por codigo.
// Los metodos privados con "Rec" son recursivos y los publicos los llaman desde la raiz.
class ArbolProductos {
private:
    NodoArbol* raiz;

    // Inserta comparando el codigo: menor va a la izquierda, mayor a la derecha
    NodoArbol* insertarRec(NodoArbol* nodo, const Producto& p) {
        if (nodo == nullptr) {
            return new NodoArbol{ p, nullptr, nullptr };   // lugar vacio: se crea el nodo
        }
        if (p.codigo < nodo->dato.codigo) {
            nodo->izquierdo = insertarRec(nodo->izquierdo, p);
        }
        else if (p.codigo > nodo->dato.codigo) {
            nodo->derecho = insertarRec(nodo->derecho, p);
        }
        return nodo;   // si el codigo ya existe, no se inserta
    }

    // Inorden: izquierdo, nodo, derecho. Muestra los productos ordenados por codigo
    void inordenRec(NodoArbol* nodo) const {
        if (nodo == nullptr) return;
        inordenRec(nodo->izquierdo);
        mostrarProducto(nodo->dato);
        inordenRec(nodo->derecho);
    }

    // Preorden: nodo, izquierdo, derecho. Visita primero la raiz de cada subarbol
    void preordenRec(NodoArbol* nodo) const {
        if (nodo == nullptr) return;
        mostrarProducto(nodo->dato);
        preordenRec(nodo->izquierdo);
        preordenRec(nodo->derecho);
    }

    // Postorden: izquierdo, derecho, nodo. Visita la raiz de cada subarbol al final
    void postordenRec(NodoArbol* nodo) const {
        if (nodo == nullptr) return;
        postordenRec(nodo->izquierdo);
        postordenRec(nodo->derecho);
        mostrarProducto(nodo->dato);
    }

    // Libera la memoria en postorden: primero los hijos y luego el nodo
    void destruirRec(NodoArbol* nodo) {
        if (nodo == nullptr) return;
        destruirRec(nodo->izquierdo);
        destruirRec(nodo->derecho);
        delete nodo;
    }

public:
    ArbolProductos() : raiz(nullptr) {}
    ~ArbolProductos() { destruirRec(raiz); }

    // El arbol no se puede copiar (evita que dos objetos compartan los mismos nodos)
    ArbolProductos(const ArbolProductos&) = delete;
    ArbolProductos& operator=(const ArbolProductos&) = delete;

    bool estaVacio() const { return raiz == nullptr; }

    // Inserta un producto en el arbol. O(log n) si esta balanceado, O(n) en el peor caso
    void insertar(const Producto& p) { raiz = insertarRec(raiz, p); }

    // Busca por codigo bajando por la izquierda o la derecha segun la comparacion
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

    // Recorridos publicos: empiezan desde la raiz
    void inorden() const { inordenRec(raiz); }
    void preorden() const { preordenRec(raiz); }
    void postorden() const { postordenRec(raiz); }
};