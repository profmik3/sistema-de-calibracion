#include "TiposInstrumentoMenu.h"
#include <iostream>

TiposInstrumentoMenu::TiposInstrumentoMenu() : Menu(4, "GESTION DE TIPOS DE INSTRUMENTO")
{
    setItem(0, "Registrar Tipo de Instrumento");
    setItem(1, "Listar Tipos de Instrumento");
    setItem(2, "Modificar Tipo de Instrumento");
    setItem(3, "Eliminar Tipo de Instrumento");
}

void TiposInstrumentoMenu::run()
{
    int opcion;
    do
    {
        dibujarMenu();
        opcion = obtenerRespuesta();

        switch (opcion)
        {
            case 1:
                _tipoInstrumentoManager.registrarTipoInstrumento();
                break;
            case 2:
                _tipoInstrumentoManager.listarTiposInstrumento();
                break;
            case 3:
                _tipoInstrumentoManager.modificarTipoInstrumento();
                break;
            case 4:
                _tipoInstrumentoManager.eliminarTipoInstrumento();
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
