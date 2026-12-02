#include "InstrumentosMenu.h"
#include <iostream>

InstrumentosMenu::InstrumentosMenu() : Menu(6, "GESTION DE INSTRUMENTOS")
{
    setItem(0, "Registrar Instrumento");
    setItem(1, "Listar Instrumentos");
    setItem(2, "Modificar Instrumento");
    setItem(3, "Eliminar Instrumento");
    setItem(4, "Consultar Instrumento por ID");
    setItem(5, "Listar Instrumentos por Tipo");
}

void InstrumentosMenu::run()
{
    int opcion;
    do
    {
        dibujarMenu();
        opcion = obtenerRespuesta();

        switch (opcion)
        {
            case 1:
                _instrumentoManager.registrarInstrumento();
                break;
            case 2:
                _instrumentoManager.listarInstrumentos();
                break;
            case 3:
                _instrumentoManager.modificarInstrumento();
                break;
            case 4:
                _instrumentoManager.eliminarInstrumento();
                break;
            case 5:
                _instrumentoManager.consultarPorID();
                break;
            case 6:
                _instrumentoManager.listarPorTipo();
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
