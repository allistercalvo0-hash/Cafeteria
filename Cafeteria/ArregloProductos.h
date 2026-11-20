#pragma once
#include <string>
#include "Producto.h"
using namespace std;

class ArregloProductos {
private:
    Producto* datos;
    int cantidad;
    int capacidad;

    void redimensionar();
    int comparar(const Producto& a, const Producto& b, int criterio) const;

public:
    ArregloProductos();
    ~ArregloProductos();

    ArregloProductos(const ArregloProductos&) = delete;
    ArregloProductos& operator=(const ArregloProductos&) = delete;

    void agregar(const Producto& p);
    bool existeCodigo(int codigo) const;
    int obtenerCantidad() const;
    const Producto& obtener(int indice) const;

    // Ordenamiento: criterio 1 = codigo, 2 = nombre, 3 = precio
    void ordenar(int criterio);

    // Busquedas (devuelven el indice, o -1 si no existe)
    int indiceDeCodigo(int codigo) const;                        // secuencial
    int busquedaSecuencialPorNombre(const string& nombre) const; // secuencial
    int busquedaBinariaPorCodigo(int codigo) const;              // binaria
};