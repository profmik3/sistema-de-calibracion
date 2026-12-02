
#include "Clientesmanager.h"
#include <iostream>
#include <limits>

ClientesManager::ClientesManager()
{
}

Cliente ClientesManager::crearCliente()
{
    std::string nombre, apellido, razonSocial, cuit, telefono, email;
    std::string calle, localidad;
    int altura;

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "Nombre de contacto: ";
    std::getline(std::cin, nombre);

    std::cout << "Apellido de contacto: ";
    std::getline(std::cin, apellido);

    std::cout << "Razon Social: ";
    std::getline(std::cin, razonSocial);

    std::cout << "CUIT: ";
    std::getline(std::cin, cuit);

    std::cout << "Calle: ";
    std::getline(std::cin, calle);

    std::cout << "Altura: ";
    std::cin >> altura;

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "Localidad: ";
    std::getline(std::cin, localidad);

    std::cout << "Telefono: ";
    std::getline(std::cin, telefono);

    std::cout << "Email: ";
    std::getline(std::cin, email);

    Direccion dir(calle, altura, localidad);
    int id = _clienteArchivo.getNewID();

    return Cliente(id, nombre, apellido, razonSocial, cuit, dir, telefono, email, true);
}

void ClientesManager::registrarCliente()
{
    std::cout << "\n--- REGISTRAR CLIENTE ---\n";
    Cliente nuevo = crearCliente();

    if (_clienteArchivo.guardar(nuevo) == ArchivoError::Ok)
    {
        std::cout << "Cliente registrado con exito. ID: " << nuevo.getIDCliente() << "\n";
    }
    else
    {
        std::cout << "Error: " << _clienteArchivo.getLastError() << "\n";
    }
}

void ClientesManager::listarClientes()
{
    std::cout << "\n--- LISTADO DE CLIENTES (POR RAZON SOCIAL) ---\n";
    int cant = _clienteArchivo.getCantidadRegistros();
    if (cant == 0)
    {
        std::cout << "No hay clientes registrados.\n";
        return;
    }

    Cliente* vec = new Cliente[cant];
    _clienteArchivo.leerTodos(vec, cant);

    // Ordenamiento alfabetico por Razon Social
    for (int i = 0; i < cant - 1; i++)
    {
        for (int j = 0; j < cant - i - 1; j++)
        {
            if (vec[j].getRazonSocial() > vec[j + 1].getRazonSocial())
            {
                Cliente aux = vec[j];
                vec[j] = vec[j + 1];
                vec[j + 1] = aux;
            }
        }
    }

    for (int i = 0; i < cant; i++)
    {
        if (vec[i].getActivo())
        {
            Direccion d = vec[i].getDireccion();
            std::cout << "ID: " << vec[i].getIDCliente()
                      << " | Razon Social: " << vec[i].getRazonSocial()
                      << " | CUIT: " << vec[i].getCuit()
                      << " | Contacto: " << vec[i].getNombre() << " " << vec[i].getApellido()
                      << " | Dir: " << d.getCalle() << " " << d.getAltura() << ", " << d.getLocalidad()
                      << " | Tel: " << vec[i].getTelefono()
                      << " | Email: " << vec[i].getEmail() << "\n";
        }
    }

    delete[] vec;
}

void ClientesManager::modificarCliente()
{
    int id;
    std::cout << "\n--- MODIFICAR CLIENTE ---\n";
    std::cout << "Ingrese ID del cliente a modificar: ";
    std::cin >> id;

    int pos = _clienteArchivo.buscarByID(id);
    if (pos == -1)
    {
        std::cout << "No se encontro el ID ingresado.\n";
        return;
    }

    Cliente reg = _clienteArchivo.leer(pos);
    if (!reg.getActivo())
    {
        std::cout << "El cliente esta dado de baja.\n";
        return;
    }

    std::string nombre, apellido, razonSocial, cuit, telefono, email;
    std::string calle, localidad;
    int altura;

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "Nuevo nombre (actual: " << reg.getNombre() << "): ";
    std::getline(std::cin, nombre);

    std::cout << "Nuevo apellido (actual: " << reg.getApellido() << "): ";
    std::getline(std::cin, apellido);

    std::cout << "Nueva Razon Social (actual: " << reg.getRazonSocial() << "): ";
    std::getline(std::cin, razonSocial);

    std::cout << "Nuevo CUIT (actual: " << reg.getCuit() << "): ";
    std::getline(std::cin, cuit);

    std::cout << "Nueva Calle: ";
    std::getline(std::cin, calle);

    std::cout << "Nueva Altura: ";
    std::cin >> altura;

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "Nueva Localidad: ";
    std::getline(std::cin, localidad);

    std::cout << "Nuevo Telefono (actual: " << reg.getTelefono() << "): ";
    std::getline(std::cin, telefono);

    std::cout << "Nuevo Email (actual: " << reg.getEmail() << "): ";
    std::getline(std::cin, email);

    reg.setNombre(nombre);
    reg.setApellido(apellido);
    reg.setRazonSocial(razonSocial);
    reg.setCuit(cuit);
    reg.setDireccion(Direccion(calle, altura, localidad));
    reg.setTelefono(telefono);
    reg.setEmail(email);

    if (_clienteArchivo.actualizar(pos, reg) == ArchivoError::Ok)
    {
        std::cout << "Cliente modificado con exito.\n";
    }
    else
    {
        std::cout << "Error: " << _clienteArchivo.getLastError() << "\n";
    }
}

void ClientesManager::eliminarCliente()
{
    int id;
    std::cout << "\n--- ELIMINAR CLIENTE ---\n";
    std::cout << "Ingrese ID del cliente a eliminar: ";
    std::cin >> id;

    int pos = _clienteArchivo.buscarByID(id);
    if (pos == -1)
    {
        std::cout << "No se encontro el ID ingresado.\n";
        return;
    }

    Cliente reg = _clienteArchivo.leer(pos);
    reg.setActivo(false);

    if (_clienteArchivo.actualizar(pos, reg) == ArchivoError::Ok)
    {
        std::cout << "Cliente eliminado (baja logica) con exito.\n";
    }
    else
    {
        std::cout << "Error: " << _clienteArchivo.getLastError() << "\n";
    }
}
