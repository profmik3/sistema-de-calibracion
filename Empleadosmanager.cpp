
#include "Empleadosmanager.h"
#include <iostream>
#include <limits>

EmpleadosManager::EmpleadosManager()
{
}

Empleado EmpleadosManager::crearEmpleado()
{
    int opcionRol;
    std::string nombre, email, telefono;

    std::cout << "Rol (0 - Tecnico | 1 - Administrativo): ";
    std::cin >> opcionRol;
    RolEmpleado rol = (opcionRol == 1) ? RolEmpleado::Administrativo : RolEmpleado::Tecnico;

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "Nombre completo: ";
    std::getline(std::cin, nombre);

    std::cout << "Email: ";
    std::getline(std::cin, email);

    std::cout << "Telefono: ";
    std::getline(std::cin, telefono);

    int legajo = _empleadoArchivo.getNewID();
    return Empleado(legajo, rol, nombre, email, telefono, true);
}

void EmpleadosManager::registrarEmpleado()
{
    std::cout << "\n--- REGISTRAR EMPLEADO ---\n";
    Empleado nuevo = crearEmpleado();

    if (_empleadoArchivo.guardar(nuevo) == ArchivoError::Ok)
    {
        std::cout << "Empleado registrado con exito. Legajo: " << nuevo.getLegajo() << "\n";
    }
    else
    {
        std::cout << "Error: " << _empleadoArchivo.getLastError() << "\n";
    }
}

void EmpleadosManager::listarEmpleados()
{
    std::cout << "\n--- LISTADO DE EMPLEADOS (POR LEGAJO) ---\n";
    int cant = _empleadoArchivo.getCantidadRegistros();
    if (cant == 0)
    {
        std::cout << "No hay empleados registrados.\n";
        return;
    }

    Empleado* vec = new Empleado[cant];
    _empleadoArchivo.leerTodos(vec, cant);

    // Ordenamiento ascendente por legajo
    for (int i = 0; i < cant - 1; i++)
    {
        for (int j = 0; j < cant - i - 1; j++)
        {
            if (vec[j].getLegajo() > vec[j + 1].getLegajo())
            {
                Empleado aux = vec[j];
                vec[j] = vec[j + 1];
                vec[j + 1] = aux;
            }
        }
    }

    for (int i = 0; i < cant; i++)
    {
        if (vec[i].getActivo())
        {
            std::string textoRol = (vec[i].getRol() == RolEmpleado::Tecnico) ? "Tecnico" : "Administrativo";
            std::cout << "Legajo: " << vec[i].getLegajo()
                      << " | Rol: " << textoRol
                      << " | Nombre: " << vec[i].getNombre()
                      << " | Email: " << vec[i].getEmail()
                      << " | Tel: " << vec[i].getTelefono() << "\n";
        }
    }

    delete[] vec;
}

void EmpleadosManager::modificarEmpleado()
{
    int legajo;
    std::cout << "\n--- MODIFICAR EMPLEADO ---\n";
    std::cout << "Ingrese Legajo del empleado a modificar: ";
    std::cin >> legajo;

    int pos = _empleadoArchivo.buscarByID(legajo);
    if (pos == -1)
    {
        std::cout << "No se encontro el legajo ingresado.\n";
        return;
    }

    Empleado reg = _empleadoArchivo.leer(pos);
    if (!reg.getActivo())
    {
        std::cout << "El empleado esta dado de baja.\n";
        return;
    }

    int opcionRol;
    std::string nuevoNombre, nuevoEmail, nuevoTel;

    std::cout << "Nuevo rol (0 - Tecnico | 1 - Administrativo): ";
    std::cin >> opcionRol;
    RolEmpleado nuevoRol = (opcionRol == 1) ? RolEmpleado::Administrativo : RolEmpleado::Tecnico;

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "Nuevo nombre (actual: " << reg.getNombre() << "): ";
    std::getline(std::cin, nuevoNombre);

    std::cout << "Nuevo email (actual: " << reg.getEmail() << "): ";
    std::getline(std::cin, nuevoEmail);

    std::cout << "Nuevo telefono (actual: " << reg.getTelefono() << "): ";
    std::getline(std::cin, nuevoTel);

    reg.setRol(nuevoRol);
    reg.setNombre(nuevoNombre);
    reg.setEmail(nuevoEmail);
    reg.setTelefono(nuevoTel);

    if (_empleadoArchivo.actualizar(pos, reg) == ArchivoError::Ok)
    {
        std::cout << "Empleado modificado con exito.\n";
    }
    else
    {
        std::cout << "Error: " << _empleadoArchivo.getLastError() << "\n";
    }
}

void EmpleadosManager::eliminarEmpleado()
{
    int legajo;
    std::cout << "\n--- ELIMINAR EMPLEADO ---\n";
    std::cout << "Ingrese Legajo del empleado a eliminar: ";
    std::cin >> legajo;

    int pos = _empleadoArchivo.buscarByID(legajo);
    if (pos == -1)
    {
        std::cout << "No se encontro el legajo ingresado.\n";
        return;
    }

    Empleado reg = _empleadoArchivo.leer(pos);
    reg.setActivo(false);

    if (_empleadoArchivo.actualizar(pos, reg) == ArchivoError::Ok)
    {
        std::cout << "Empleado eliminado (baja logica) con exito.\n";
    }
    else
    {
        std::cout << "Error: " << _empleadoArchivo.getLastError() << "\n";
    }
}
