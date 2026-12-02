#include <iostream>
#include <limits>
#include <string>
#include "ArregloProductos.h"
#include "ArregloPedidos.h"
#include "Cola.h"
#include "Pila.h"
#include "ListaProcesados.h"
#include "Arbol.h"
using namespace std;

// ============================================================
// Funciones auxiliares de lectura con validacion
// ============================================================

int leerEntero(const string& mensaje) 
{
    int valor;
    cout << mensaje;
    while (!(cin >> valor)) 
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Entrada invalida. " << mensaje;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return valor;
}


double leerDouble(const string& mensaje) 
{
    double valor;
    cout << mensaje;
    while (!(cin >> valor) || valor < 0) 
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Entrada invalida. " << mensaje;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return valor;
}

// ============================================================
// Gestion de productos (arreglo dinamico + arbol binario)
// ============================================================

void agregarProducto(ArregloProductos& productos, ArbolProductos& arbol,
    PilaHistorial& historial) 
{
    Producto p;

    p.codigo = leerEntero("Codigo: ");
    if (p.codigo <= 0) 
    {
        cout << "El codigo debe ser mayor que cero.\n";
        return;
    }
    if (productos.existeCodigo(p.codigo)) 
    {
        cout << "Ya existe un producto con ese codigo.\n";
        return;
    }

    cout << "Nombre: ";
    getline(cin, p.nombre);
    if (p.nombre.empty()) 
    {
        cout << "El nombre no puede estar vacio.\n";
        return;
    }

    cout << "Categoria: ";
    getline(cin, p.categoria);
    if (p.categoria.empty()) 
    {
        cout << "La categoria no puede estar vacia.\n";
        return;
    }

    p.precio = leerDouble("Precio: ");
    if (p.precio <= 0) 
    {
        cout << "El precio debe ser mayor que cero.\n";
        return;
    }

    int disponible = leerEntero("Disponible (1 = si, 0 = no): ");
    if (disponible != 0 && disponible != 1) 
    {
        cout << "Disponibilidad invalida. Use 1 o 0.\n";
        return;
    }
    p.disponible = (disponible == 1);

    productos.agregar(p);
    arbol.insertar(p);
    historial.apilar("Producto #" + to_string(p.codigo) + " agregado");
    cout << "Producto agregado.\n";
}
void mostrarProductos(const ArregloProductos& productos) 
{
    if (productos.obtenerCantidad() == 0) 
    {
        cout << "No hay productos registrados.\n";
        return;
    }
    for (int i = 0; i < productos.obtenerCantidad(); i++) 
    {
        mostrarProducto(productos.obtener(i));
    }
}

void consultarProducto(const ArregloProductos& productos) 
{
    int codigo = leerEntero("Codigo a consultar: ");
    int pos = productos.indiceDeCodigo(codigo);
    if (pos == -1) cout << "Producto no encontrado.\n";
    else mostrarProducto(productos.obtener(pos));
}

void ordenarProductos(ArregloProductos& productos) 
{
    if (productos.obtenerCantidad() == 0) 
    {
        cout << "No hay productos para ordenar.\n";
        return;
    }
    cout << "Ordenar por: 1. Codigo  2. Nombre  3. Precio\n";
    int criterio = leerEntero("Criterio: ");
    if (criterio < 1 || criterio > 3) 
    {
        cout << "Criterio invalido.\n";
        return;
    }
    productos.ordenar(criterio);
    mostrarProductos(productos);
}

void buscarProducto(ArregloProductos& productos) 
{
    cout << "Buscar por: 1. Codigo (secuencial)  2. Nombre (secuencial)  3. Codigo (binaria)\n";
    int tipo = leerEntero("Tipo: ");
    int pos = -1;

    if (tipo == 1) 
    {
        pos = productos.indiceDeCodigo(leerEntero("Codigo: "));
    }
    else if (tipo == 2) 
    {
        string nombre;
        cout << "Nombre exacto: ";
        getline(cin, nombre);
        pos = productos.busquedaSecuencialPorNombre(nombre);
    }
    else if (tipo == 3) 
    {
        productos.ordenar(1);
        cout << "(El arreglo se ordeno por codigo para la busqueda binaria)\n";
        pos = productos.busquedaBinariaPorCodigo(leerEntero("Codigo: "));
    }
    else 
    {
        cout << "Tipo invalido.\n";
        return;
    }

    if (pos == -1) cout << "Producto no encontrado.\n";
    else mostrarProducto(productos.obtener(pos));
}

void menuProductos(ArregloProductos& productos, ArbolProductos& arbol,
    PilaHistorial& historial) 
{
    int opcion;
    do {
        cout << "\n=== GESTION DE PRODUCTOS ===\n"
            << "1. Agregar producto\n"
            << "2. Mostrar productos\n"
            << "3. Consultar producto\n"
            << "4. Ordenar productos\n"
            << "5. Buscar producto\n"
            << "0. Volver\n";
        opcion = leerEntero("Opcion: ");

        switch (opcion) 
        {
        case 1: agregarProducto(productos, arbol, historial); break;
        case 2: mostrarProductos(productos); break;
        case 3: consultarProducto(productos); break;
        case 4: ordenarProductos(productos); break;
        case 5: buscarProducto(productos); break;
        case 0: break;
        default: cout << "Opcion invalida.\n";
        }
    } while (opcion != 0);
}

// ============================================================
// Pedidos (cola FIFO + lista enlazada + arreglo de registro)
// ============================================================

void registrarPedido(ArregloProductos& productos, ColaPedidos& pendientes,
    ArregloPedidos& registro, PilaHistorial& historial,
    int& siguienteNumero) {
    if (productos.obtenerCantidad() == 0) 
    {
        cout << "Primero debe registrar productos.\n";
        return;
    }

    Pedido pedido;
    cout << "Nombre del cliente: ";
    getline(cin, pedido.cliente);
    if (pedido.cliente.empty()) 
    {
        cout << "El nombre no puede estar vacio.\n";
        return;
    }

    int codigo = leerEntero("Codigo del producto: ");
    int pos = productos.indiceDeCodigo(codigo);
    if (pos == -1) 
    {
        cout << "Producto no encontrado.\n";
        return;
    }

    const Producto& prod = productos.obtener(pos);
    if (!prod.disponible) 
    {
        cout << "El producto no esta disponible.\n";
        return;
    }

    int cantidad = leerEntero("Cantidad: ");
    if (cantidad <= 0) 
    {
        cout << "La cantidad debe ser mayor que cero.\n";
        return;
    }

    pedido.numero = siguienteNumero;
    pedido.codigoProducto = prod.codigo;
    pedido.nombreProducto = prod.nombre;
    pedido.cantidad = cantidad;
    pedido.precioUnitario = prod.precio;
    pedido.total = cantidad * prod.precio;   
    pedido.estado = "Pendiente";

    pendientes.encolar(pedido);             
    registro.agregar(pedido);               
    historial.apilar("Pedido #" + to_string(pedido.numero) + " registrado");
    siguienteNumero++;

    cout << "Pedido registrado:\n";
    mostrarPedido(pedido);
}

void verPedidosPendientes(const ColaPedidos& pendientes) 
{
    if (pendientes.estaVacia()) 
    {
        cout << "No hay pedidos pendientes.\n";
        return;
    }

    Pedido siguiente;
    pendientes.verFrente(siguiente);
    cout << "Siguiente a atender: pedido #" << siguiente.numero
        << " (" << siguiente.cliente << ")\n\n";

    cout << "Pedidos pendientes (el primero es el siguiente en atenderse):\n";
    pendientes.mostrar();
}

void procesarPedido(ColaPedidos& pendientes, ListaProcesados& procesados,
    ArregloPedidos& registro, PilaHistorial& historial) 
{
    Pedido pedido;
    if (!pendientes.verFrente(pedido)) 
    {
        cout << "No hay pedidos pendientes.\n";
        return;
    }

    cout << "Siguiente pedido a atender:\n";
    mostrarPedido(pedido);

    pendientes.desencolar(pedido);
    pedido.estado = "Entregado";
    procesados.agregar(pedido);
    registro.actualizarEstado(pedido.numero, "Entregado");

    cout << "Pedido procesado:\n";
    mostrarPedido(pedido);
    cout << "Quedan " << pendientes.obtenerTamano() << " pedido(s) pendiente(s).\n";

    historial.apilar("Pedido #" + to_string(pedido.numero) + " entregado");
}

void cancelarPedido(ColaPedidos& pendientes, ArregloPedidos& registro,
    PilaHistorial& historial) 
{
    if (pendientes.estaVacia()) 
    {
        cout << "No hay pedidos pendientes para cancelar.\n";
        return;
    }

    int numero = leerEntero("Numero del pedido a cancelar: ");
    Pedido cancelado;
    if (!pendientes.eliminarPorNumero(numero, cancelado)) 
    {
        cout << "Ese pedido no esta pendiente (no existe o ya fue procesado).\n";
        return;
    }

    registro.actualizarEstado(numero, "Cancelado");
    historial.apilar("Pedido #" + to_string(numero) + " cancelado");
    cout << "Pedido #" << numero << " cancelado.\n";
}

void consultarEstado(const ArregloPedidos& registro) 
{
    Pedido p;
    if (registro.buscar(leerEntero("Numero de pedido: "), p)) 
    {
        cout << "El pedido #" << p.numero << " esta: " << p.estado << endl;
    }
    else 
    {
        cout << "Pedido no encontrado.\n";
    }
}

void menuConsultarPedidos(const ArregloPedidos& registro, const ColaPedidos& pendientes,
    const ListaProcesados& procesados) 
{
    int opcion;
    do {
        cout << "\n=== CONSULTAR PEDIDOS ===\n"
            << "1. Mostrar todos los pedidos\n"
            << "2. Buscar pedido por numero\n"
            << "3. Consultar estado de un pedido\n"
            << "4. Mostrar pedidos procesados\n"
            << "5. Mostrar pedidos pendientes\n"
            << "0. Volver\n";
        opcion = leerEntero("Opcion: ");

        if (opcion == 1) 
        {
            if (registro.obtenerCantidad() == 0) cout << "No hay pedidos registrados.\n";
            else registro.mostrar();
        }
        else if (opcion == 2) 
        {
            Pedido p;
            if (registro.buscar(leerEntero("Numero de pedido: "), p)) mostrarPedido(p);
            else cout << "Pedido no encontrado.\n";
        }
        else if (opcion == 3) 
        {
            consultarEstado(registro);
        }
        else if (opcion == 4) 
        {
            if (procesados.estaVacia()) cout << "No hay pedidos procesados.\n";
            else procesados.mostrar();
        }
        else if (opcion == 5) 
        {
            verPedidosPendientes(pendientes);
        }
        else if (opcion != 0) 
        {
            cout << "Opcion invalida.\n";
        }
    } while (opcion != 0);
}

void menuPedidosProcesados(ListaProcesados& procesados, PilaHistorial& historial) 
{
    int opcion;
    do {
        cout << "\n=== PEDIDOS PROCESADOS ===\n"
            << "1. Mostrar pedidos procesados\n"
            << "2. Buscar pedido procesado\n"
            << "3. Eliminar pedido procesado\n"
            << "0. Volver\n";
        opcion = leerEntero("Opcion: ");

        if (opcion == 1) 
        {
            if (procesados.estaVacia()) cout << "No hay pedidos procesados.\n";
            else procesados.mostrar();
        }
        else if (opcion == 2) 
        {
            Pedido p;
            if (procesados.buscar(leerEntero("Numero de pedido: "), p)) mostrarPedido(p);
            else cout << "Pedido no encontrado.\n";
        }
        else if (opcion == 3) 
        {
            int numero = leerEntero("Numero de pedido a eliminar: ");
            if (procesados.eliminar(numero)) 
            {
                historial.apilar("Pedido #" + to_string(numero) + " eliminado");
                cout << "Pedido eliminado.\n";
            }
            else 
            {
                cout << "Pedido no encontrado.\n";
            }
        }
        else if (opcion != 0) 
        {
            cout << "Opcion invalida.\n";
        }
    } while (opcion != 0);
}

// ============================================================
// Historial (pila LIFO) y arbol de productos (BST)
// ============================================================

void mostrarHistorial(const PilaHistorial& historial) 
{
    if (historial.estaVacia()) 
    {
        cout << "No hay operaciones registradas.\n";
        return;
    }
    cout << "\nHISTORIAL DE OPERACIONES\n";
    historial.mostrar();
}

void menuArbol(const ArbolProductos& arbol) 
{
    int opcion;
    do 
    {
        cout << "\n=== ARBOL DE PRODUCTOS ===\n"
            << "1. Buscar producto por codigo\n"
            << "2. Recorrido inorden\n"
            << "3. Recorrido preorden\n"
            << "4. Recorrido postorden\n"
            << "0. Volver\n";
        opcion = leerEntero("Opcion: ");

        if (opcion >= 1 && opcion <= 4 && arbol.estaVacio()) 
        {
            cout << "El arbol esta vacio.\n";
            continue;
        }

        if (opcion == 1) 
        {
            Producto p;
            if (arbol.buscar(leerEntero("Codigo: "), p)) mostrarProducto(p);
            else cout << "Producto no encontrado.\n";
        }
        else if (opcion == 2) 
        {
            cout << "Inorden (ordenado por codigo):\n";
            arbol.inorden();
        }
        else if (opcion == 3) 
        {
            cout << "Preorden:\n";
            arbol.preorden();
        }
        else if (opcion == 4) 
        {
            cout << "Postorden:\n";
            arbol.postorden();
        }
        else if (opcion != 0) 
        {
            cout << "Opcion invalida.\n";
        }
    } while (opcion != 0);
}

// ============================================================
// Programa principal
// ============================================================

int main() 
{
    ArregloProductos productos;   
    ArbolProductos arbol;        
    ArregloPedidos registro;      
    ColaPedidos pendientes;       
    ListaProcesados procesados;   
    PilaHistorial historial;     
    int siguienteNumero = 1;
    int opcion;

    do 
    {
        cout << "\n========================================\n"
            << "     SISTEMA DE GESTION DE CAFETERIA\n"
            << "========================================\n"
            << "1. Gestion de productos\n"
            << "2. Registrar pedido\n"
            << "3. Ver pedidos pendientes\n"
            << "4. Procesar pedido\n"
            << "5. Cancelar pedido\n"
            << "6. Consultar pedidos\n"
            << "7. Pedidos procesados (lista enlazada)\n"
            << "8. Historial de operaciones\n"
            << "9. Arbol de productos\n"
            << "10. Salir\n";
        opcion = leerEntero("Seleccione una opcion: ");

        switch (opcion) 
        {
        case 1: menuProductos(productos, arbol, historial); break;
        case 2: registrarPedido(productos, pendientes, registro, historial, siguienteNumero); break;
        case 3: verPedidosPendientes(pendientes); break;
        case 4: procesarPedido(pendientes, procesados, registro, historial); break;
        case 5: cancelarPedido(pendientes, registro, historial); break;
        case 6: menuConsultarPedidos(registro, pendientes, procesados); break;
        case 7: menuPedidosProcesados(procesados, historial); break;
        case 8: mostrarHistorial(historial); break;
        case 9: menuArbol(arbol); break;
        case 10: cout << "Saliendo...\n"; break;
        default: cout << "Opcion invalida.\n";
        }
    } while (opcion != 10);

    return 0;
}