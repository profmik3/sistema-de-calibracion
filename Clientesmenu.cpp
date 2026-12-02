
#include "Clientesmenu.h"
#include <iostream>

ClientesMenu::ClientesMenu() : Menu(4, "GESTION DE CLIENTES")
{
    setItem(0, "Registrar Cliente");
    setItem(1, "Listar Clientes");
    setItem(2, "Modificar Cliente");
    setItem(3, "Eliminar Cliente");
}

void ClientesMenu::run()
{
    int opcion;
    do
    {
        dibujarMenu();
        opcion = obtenerRespuesta();

        switch (opcion)
        {
            case 1:
                _clienteManager.registrarCliente();
                break;
            case 2:
                _clienteManager.listarClientes();
                break;
            case 3:
                _clienteManager.modificarCliente();
                break;
            case 4:
                _clienteManager.eliminarCliente();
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
