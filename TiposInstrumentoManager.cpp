
#include "TiposInstrumentoManager.h"
#include <iostream>
#include <limits>

TiposInstrumentoManager::TiposInstrumentoManager()
{
}

TipoInstrumento TiposInstrumentoManager::crearTipoInstrumento()
{
    std::string nombre;
    float precioBase;

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "Nombre del tipo de instrumento: ";
    std::getline(std::cin, nombre);

    std::cout << "Precio base de calibracion: $";
    std::cin >> precioBase;

    int id = _tipoInstrumentoArchivo.getNewID();
    return TipoInstrumento(id, nombre, precioBase, true);
}

void TiposInstrumentoManager::registrarTipoInstrumento()
{
    std::cout << "\n--- REGISTRAR TIPO DE INSTRUMENTO ---\n";
    TipoInstrumento nuevo = crearTipoInstrumento();

    if (_tipoInstrumentoArchivo.guardar(nuevo) == ArchivoError::Ok)
    {
        std::cout << "Tipo registrado con exito. ID: " << nuevo.getIDTipo() << "\n";
    }
    else
    {
        std::cout << "Error: " << _tipoInstrumentoArchivo.getLastError() << "\n";
    }
}

void TiposInstrumentoManager::listarTiposInstrumento()
{
    std::cout << "\n--- LISTADO DE TIPOS DE INSTRUMENTO (ALFABETICO) ---\n";
    int cant = _tipoInstrumentoArchivo.getCantidadRegistros();
    if (cant == 0)
    {
        std::cout << "No hay tipos de instrumento registrados.\n";
        return;
    }

    TipoInstrumento* vec = new TipoInstrumento[cant];
    _tipoInstrumentoArchivo.leerTodos(vec, cant);

    // Ordenamiento alfabetico por nombre (burbuja)
    for (int i = 0; i < cant - 1; i++)
    {
        for (int j = 0; j < cant - i - 1; j++)
        {
            if (vec[j].getNombre() > vec[j + 1].getNombre())
            {
                TipoInstrumento aux = vec[j];
                vec[j] = vec[j + 1];
                vec[j + 1] = aux;
            }
        }
    }

    for (int i = 0; i < cant; i++)
    {
        if (vec[i].getActivo())
        {
            std::cout << "ID: " << vec[i].getIDTipo()
                      << " | Nombre: " << vec[i].getNombre()
                      << " | Precio Base: $" << vec[i].getPrecioBase() << "\n";
        }
    }

    delete[] vec;
}

void TiposInstrumentoManager::modificarTipoInstrumento()
{
    int id;
    std::cout << "\n--- MODIFICAR TIPO DE INSTRUMENTO ---\n";
    std::cout << "Ingrese ID del tipo a modificar: ";
    std::cin >> id;

    int pos = _tipoInstrumentoArchivo.buscarByID(id);
    if (pos == -1)
    {
        std::cout << "No se encontro el ID ingresado.\n";
        return;
    }

    TipoInstrumento reg = _tipoInstrumentoArchivo.leer(pos);
    if (!reg.getActivo())
    {
        std::cout << "El registro esta dado de baja.\n";
        return;
    }

    std::string nuevoNombre;
    float nuevoPrecio;

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "Nuevo nombre (actual: " << reg.getNombre() << "): ";
    std::getline(std::cin, nuevoNombre);

    std::cout << "Nuevo precio base (actual: $" << reg.getPrecioBase() << "): $";
    std::cin >> nuevoPrecio;

    reg.setNombre(nuevoNombre);
    reg.setPrecioBase(nuevoPrecio);

    if (_tipoInstrumentoArchivo.actualizar(pos, reg) == ArchivoError::Ok)
    {
        std::cout << "Tipo modificado con exito.\n";
    }
    else
    {
        std::cout << "Error: " << _tipoInstrumentoArchivo.getLastError() << "\n";
    }
}

void TiposInstrumentoManager::eliminarTipoInstrumento()
{
    int id;
    std::cout << "\n--- ELIMINAR TIPO DE INSTRUMENTO ---\n";
    std::cout << "Ingrese ID del tipo a eliminar: ";
    std::cin >> id;

    int pos = _tipoInstrumentoArchivo.buscarByID(id);
    if (pos == -1)
    {
        std::cout << "No se encontro el ID ingresado.\n";
        return;
    }

    TipoInstrumento reg = _tipoInstrumentoArchivo.leer(pos);
    reg.setActivo(false);

    if (_tipoInstrumentoArchivo.actualizar(pos, reg) == ArchivoError::Ok)
    {
        std::cout << "Tipo eliminado (baja logica) con exito.\n";
    }
    else
    {
        std::cout << "Error: " << _tipoInstrumentoArchivo.getLastError() << "\n";
    }
}
