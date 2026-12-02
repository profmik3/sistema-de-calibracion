#include "InstrumentosManager.h"
#include "ClienteArchivo.h"
#include "TipoinstrumentoArchivo.h"
#include <iostream>

InstrumentosManager::InstrumentosManager()
{
}

std::string InstrumentosManager::magnitudToString(Magnitud magnitud)
{
    if (magnitud == Magnitud::Temperatura)
    {
        return "Temperatura";
    }
    return "Presion";
}

Magnitud InstrumentosManager::pedirMagnitud()
{
    int opcion;
    do
    {
        std::cout << "Magnitud (0 - Presion | 1 - Temperatura): ";
        std::cin >> opcion;
        if (opcion != 0 && opcion != 1)
        {
            std::cout << "Opcion incorrecta.\n";
        }
    } while (opcion != 0 && opcion != 1);

    return (opcion == 1) ? Magnitud::Temperatura : Magnitud::Presion;
}

bool InstrumentosManager::existeCliente(int idCliente)
{
    ClienteArchivo archivoClientes;
    int pos = archivoClientes.buscarByID(idCliente);
    if (pos == -1)
    {
        return false;
    }
    return archivoClientes.leer(pos).getActivo();
}

bool InstrumentosManager::existeTipo(int idTipo)
{
    TipoInstrumentoArchivo archivoTipos;
    int pos = archivoTipos.buscarByID(idTipo);
    if (pos == -1)
    {
        return false;
    }
    return archivoTipos.leer(pos).getActivo();
}

Instrumento InstrumentosManager::crearInstrumento()
{
    int idCliente, idTipo;

    std::cout << "ID del cliente propietario: ";
    std::cin >> idCliente;
    while (!existeCliente(idCliente))
    {
        std::cout << "El cliente no existe o esta dado de baja. Ingrese otro ID: ";
        std::cin >> idCliente;
    }

    std::cout << "ID del tipo de instrumento: ";
    std::cin >> idTipo;
    while (!existeTipo(idTipo))
    {
        std::cout << "El tipo no existe o esta dado de baja. Ingrese otro ID: ";
        std::cin >> idTipo;
    }

    Magnitud magnitud = pedirMagnitud();

    int id = _instrumentoArchivo.getNewID();
    return Instrumento(id, idCliente, idTipo, magnitud, true);
}

void InstrumentosManager::mostrarInstrumento(Instrumento reg)
{
    ClienteArchivo archivoClientes;
    TipoInstrumentoArchivo archivoTipos;

    std::string razonSocial = "(no encontrado)";
    int posCliente = archivoClientes.buscarByID(reg.getIDCliente());
    if (posCliente != -1)
    {
        razonSocial = archivoClientes.leer(posCliente).getRazonSocial();
    }

    std::string nombreTipo = "(no encontrado)";
    int posTipo = archivoTipos.buscarByID(reg.getIDTipo());
    if (posTipo != -1)
    {
        nombreTipo = archivoTipos.leer(posTipo).getNombre();
    }

    std::cout << "ID: " << reg.getIDInstrumento()
              << " | Cliente: " << reg.getIDCliente() << " - " << razonSocial
              << " | Tipo: " << reg.getIDTipo() << " - " << nombreTipo
              << " | Magnitud: " << magnitudToString(reg.getMagnitud()) << "\n";
}

void InstrumentosManager::registrarInstrumento()
{
    std::cout << "\n--- REGISTRAR INSTRUMENTO ---\n";
    Instrumento nuevo = crearInstrumento();

    if (_instrumentoArchivo.guardar(nuevo) == ArchivoError::Ok)
    {
        std::cout << "Instrumento registrado con exito. ID: " << nuevo.getIDInstrumento() << "\n";
    }
    else
    {
        std::cout << "Error: " << _instrumentoArchivo.getLastError() << "\n";
    }
}

void InstrumentosManager::listarInstrumentos()
{
    std::cout << "\n--- LISTADO DE INSTRUMENTOS (AGRUPADOS POR TIPO) ---\n";
    int cant = _instrumentoArchivo.getCantidadRegistros();
    if (cant == 0)
    {
        std::cout << "No hay instrumentos registrados.\n";
        return;
    }

    Instrumento* vec = new Instrumento[cant];
    _instrumentoArchivo.leerTodos(vec, cant);

    // Ordenamiento por tipo de instrumento (burbuja), para poder agruparlos
    for (int i = 0; i < cant - 1; i++)
    {
        for (int j = 0; j < cant - i - 1; j++)
        {
            if (vec[j].getIDTipo() > vec[j + 1].getIDTipo())
            {
                Instrumento aux = vec[j];
                vec[j] = vec[j + 1];
                vec[j + 1] = aux;
            }
        }
    }

    TipoInstrumentoArchivo archivoTipos;
    int tipoActual = -1;
    int mostrados = 0;

    for (int i = 0; i < cant; i++)
    {
        if (vec[i].getActivo())
        {
            // Cuando cambia el tipo, se muestra el encabezado del grupo
            if (vec[i].getIDTipo() != tipoActual)
            {
                tipoActual = vec[i].getIDTipo();

                std::string nombreTipo = "(no encontrado)";
                int posTipo = archivoTipos.buscarByID(tipoActual);
                if (posTipo != -1)
                {
                    nombreTipo = archivoTipos.leer(posTipo).getNombre();
                }

                std::cout << "\n== TIPO " << tipoActual << ": " << nombreTipo << " ==\n";
            }

            mostrarInstrumento(vec[i]);
            mostrados++;
        }
    }

    if (mostrados == 0)
    {
        std::cout << "No hay instrumentos activos.\n";
    }

    delete[] vec;
}

void InstrumentosManager::modificarInstrumento()
{
    int id;
    std::cout << "\n--- MODIFICAR INSTRUMENTO ---\n";
    std::cout << "Ingrese ID del instrumento a modificar: ";
    std::cin >> id;

    int pos = _instrumentoArchivo.buscarByID(id);
    if (pos == -1)
    {
        std::cout << "No se encontro el ID ingresado.\n";
        return;
    }

    Instrumento reg = _instrumentoArchivo.leer(pos);
    if (!reg.getActivo())
    {
        std::cout << "El instrumento esta dado de baja.\n";
        return;
    }

    int nuevoTipo;
    std::cout << "Nuevo ID de tipo (actual: " << reg.getIDTipo() << "): ";
    std::cin >> nuevoTipo;
    while (!existeTipo(nuevoTipo))
    {
        std::cout << "El tipo no existe o esta dado de baja. Ingrese otro ID: ";
        std::cin >> nuevoTipo;
    }

    std::cout << "Magnitud actual: " << magnitudToString(reg.getMagnitud()) << "\n";
    Magnitud nuevaMagnitud = pedirMagnitud();

    reg.setIDTipo(nuevoTipo);
    reg.setMagnitud(nuevaMagnitud);

    if (_instrumentoArchivo.actualizar(pos, reg) == ArchivoError::Ok)
    {
        std::cout << "Instrumento modificado con exito.\n";
    }
    else
    {
        std::cout << "Error: " << _instrumentoArchivo.getLastError() << "\n";
    }
}

void InstrumentosManager::eliminarInstrumento()
{
    int id;
    std::cout << "\n--- ELIMINAR INSTRUMENTO ---\n";
    std::cout << "Ingrese ID del instrumento a eliminar: ";
    std::cin >> id;

    int pos = _instrumentoArchivo.buscarByID(id);
    if (pos == -1)
    {
        std::cout << "No se encontro el ID ingresado.\n";
        return;
    }

    Instrumento reg = _instrumentoArchivo.leer(pos);
    reg.setActivo(false);

    if (_instrumentoArchivo.actualizar(pos, reg) == ArchivoError::Ok)
    {
        std::cout << "Instrumento eliminado (baja logica) con exito.\n";
    }
    else
    {
        std::cout << "Error: " << _instrumentoArchivo.getLastError() << "\n";
    }
}

void InstrumentosManager::consultarPorID()
{
    int id;
    std::cout << "\n--- CONSULTAR INSTRUMENTO POR ID ---\n";
    std::cout << "Ingrese ID del instrumento: ";
    std::cin >> id;

    int pos = _instrumentoArchivo.buscarByID(id);
    if (pos == -1)
    {
        std::cout << "No se encontro el ID ingresado.\n";
        return;
    }

    Instrumento reg = _instrumentoArchivo.leer(pos);
    if (!reg.getActivo())
    {
        std::cout << "El instrumento esta dado de baja.\n";
        return;
    }

    mostrarInstrumento(reg);
}

void InstrumentosManager::listarPorTipo()
{
    int idTipo;
    std::cout << "\n--- LISTAR INSTRUMENTOS POR TIPO ---\n";
    std::cout << "Ingrese ID del tipo de instrumento: ";
    std::cin >> idTipo;

    int cant = _instrumentoArchivo.getCantidadRegistros();
    int encontrados = 0;

    for (int i = 0; i < cant; i++)
    {
        Instrumento reg = _instrumentoArchivo.leer(i);
        if (reg.getActivo() && reg.getIDTipo() == idTipo)
        {
            mostrarInstrumento(reg);
            encontrados++;
        }
    }

    std::cout << "Total de instrumentos del tipo " << idTipo << ": " << encontrados << "\n";
}
