#include "ArregloProductos.h"


ArregloProductos::ArregloProductos() {
    capacidad = 4;
    cantidad = 0;
    datos = new Producto[capacidad];
}

ArregloProductos::~ArregloProductos() {
    delete[] datos;
}

void ArregloProductos::redimensionar() {
    int nuevaCapacidad = capacidad * 2;
    Producto* nuevo = new Producto[nuevaCapacidad];

    for (int i = 0; i < cantidad; i++) {
        nuevo[i] = datos[i];
    }

    delete[] datos;
    datos = nuevo;
    capacidad = nuevaCapacidad;
}

void ArregloProductos::agregar(const Producto& p) {
    if (cantidad == capacidad) {
        redimensionar();
    }
    datos[cantidad] = p;
    cantidad++;
}

bool ArregloProductos::existeCodigo(int codigo) const {
    return indiceDeCodigo(codigo) != -1;
}

int ArregloProductos::indiceDeCodigo(int codigo) const {
    for (int i = 0; i < cantidad; i++) {
        if (datos[i].codigo == codigo) return i;
    }
    return -1;
}

int ArregloProductos::obtenerCantidad() const {
    return cantidad;
}

const Producto& ArregloProductos::obtener(int indice) const {
    return datos[indice];
}

// Devuelve negativo si a va antes que b, 0 si son iguales, positivo si va despues
int ArregloProductos::comparar(const Producto& a, const Producto& b, int criterio) const {
    if (criterio == 1) {
        return a.codigo - b.codigo;
    }
    if (criterio == 2) {
        return a.nombre.compare(b.nombre);
    }
    // criterio 3: precio
    if (a.precio < b.precio) return -1;
    if (a.precio > b.precio) return 1;
    return 0;
}

// Insertion Sort
void ArregloProductos::ordenar(int criterio) {
    for (int i = 1; i < cantidad; i++) {
        Producto actual = datos[i];
        int j = i - 1;

        while (j >= 0 && comparar(datos[j], actual, criterio) > 0) {
            datos[j + 1] = datos[j];
            j--;
        }
        datos[j + 1] = actual;
    }
}

int ArregloProductos::busquedaSecuencialPorNombre(const string& nombre) const {
    for (int i = 0; i < cantidad; i++) {
        if (datos[i].nombre == nombre) return i;
    }
    return -1;
}

// Requiere que el arreglo este ordenado por codigo
int ArregloProductos::busquedaBinariaPorCodigo(int codigo) const {
    int inicio = 0;
    int fin = cantidad - 1;

    while (inicio <= fin) {
        int medio = inicio + (fin - inicio) / 2;

        if (datos[medio].codigo == codigo) return medio;
        if (datos[medio].codigo < codigo) inicio = medio + 1;
        else fin = medio - 1;
    }
    return -1;
}