# Sistema de Gestión de Pedidos de una Cafetería

**Integrante:** Allister Barrantes Calvo

**Curso:** Organización de Archivos y Estructuras de Datos

**Profesor:** Ing. Joshua Granados Loría

## ¿Qué hace el programa?

Es un programa de consola en C++ para manejar una cafetería. Permite:

- Registrar, ordenar y buscar productos del menú.
- Registrar pedidos de clientes (el total se calcula solo).
- Atender los pedidos en orden de llegada.
- Ver el historial de lo que se ha hecho.

Los datos se guardan solo en memoria: al cerrar el programa se pierden.

## Objetivo

Aplicar estructuras de datos hechas desde cero en C++, junto con algoritmos de búsqueda y ordenamiento, para resolver un problema real.

## Estructuras de datos usadas

| Estructura | Para qué se usa |
|---|---|
| Arreglo dinámico | Guardar los productos y el registro de pedidos |
| Cola | Pedidos pendientes (el primero en llegar es el primero en atenderse) |
| Lista enlazada | Pedidos ya procesados |
| Pila | Historial de operaciones (la más reciente aparece primero) |
| Árbol binario de búsqueda | Organizar y buscar productos por código |

También se usan: Insertion Sort, búsqueda secuencial y búsqueda binaria.

## Lenguaje

C++

## Requisitos

- Windows
- Visual Studio con la carga de trabajo "Desarrollo de escritorio con C++"
- Git

## Cómo clonar el repositorio

```bash
git clone https://github.com/allistercalvo0-hash/Cafeteria.git
```

## Cómo ejecutar el programa

1. Abrir `Cafeteria.slnx` con Visual Studio.
2. Elegir `Debug` y `x64`.
3. Presionar `Ctrl + F5`.
4. Usar el menú escribiendo el número de cada opción.

## Uso de inteligencia artificial

- **Herramienta:** Claude (Anthropic).
- **Para qué:** revisar el código, sugerir validaciones, escribir comentarios y apoyar la documentación.
- **Qué hice yo:** escribí la estructura del programa completos y los menús, probé cada opción con datos válidos e inválidos, compilé y corregí los archivos para obtener el programa correcto, analicé el código para poder explicarlo correctamente, hice los commits y subí el proyecto a GitHub.
