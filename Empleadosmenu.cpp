
#include "Empleadosmenu.h"
#include <iostream>

EmpleadosMenu::EmpleadosMenu() : Menu(4, "GESTION DE EMPLEADOS")
{
    setItem(0, "Registrar Empleado");
    setItem(1, "Listar Empleados");
    setItem(2, "Modificar Empleado");
    setItem(3, "Eliminar Empleado");
}

void EmpleadosMenu::run()
{
    int opcion;
    do
    {
        dibujarMenu();
        opcion = obtenerRespuesta();

        switch (opcion)
        {
            case 1:
                _empleadoManager.registrarEmpleado();
                break;
            case 2:
                _empleadoManager.listarEmpleados();
                break;
            case 3:
                _empleadoManager.modificarEmpleado();
                break;
            case 4:
                _empleadoManager.eliminarEmpleado();
                break;
            case 0:
                std::cout << "Volviendo al menu principal...\n";
                break;
            default:
                std::cout << "Opcion incorrecta.\n";
                break;
        }

        if (opcion != 0)
        {
            pausar();
        }
    } while (opcion != 0);
}
