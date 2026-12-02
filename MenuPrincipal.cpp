#include "MenuPrincipal.h"
#include "Clientesmenu.h"
#include "Empleadosmenu.h"
#include "TiposInstrumentoMenu.h"
#include "InstrumentosMenu.h"
#include "OrdenesDeTrabajoMenu.h"
#include "FacturasMenu.h"
#include "InformesMenu.h"
#include <iostream>

MenuPrincipal::MenuPrincipal() : Menu(7, "SISTEMA DE CALIBRACION DE INSTRUMENTOS")
{
    setItem(0, "Clientes");
    setItem(1, "Empleados");
    setItem(2, "Tipos de Instrumento");
    setItem(3, "Instrumentos");
    setItem(4, "Ordenes de Trabajo");
    setItem(5, "Facturas");
    setItem(6, "Informes");
}

void MenuPrincipal::run()
{
    int opcion;
    do
    {
        dibujarMenu();
        opcion = obtenerRespuesta();

        switch (opcion)
        {
            case 1:
            {
                ClientesMenu menuClientes;
                menuClientes.run();
                break;
            }
            case 2:
            {
                EmpleadosMenu menuEmpleados;
                menuEmpleados.run();
                break;
            }
            case 3:
            {
                TiposInstrumentoMenu menuTipos;
                menuTipos.run();
                break;
            }
            case 4:
            {
                InstrumentosMenu menuInstrumentos;
                menuInstrumentos.run();
                break;
            }
            case 5:
            {
                OrdenesDeTrabajoMenu menuOrdenes;
                menuOrdenes.run();
                break;
            }
            case 6:
            {
                FacturasMenu menuFacturas;
                menuFacturas.run();
                break;
            }
            case 7:
            {
                InformesMenu menuInformes;
                menuInformes.run();
                break;
            }
            case 0:
                std::cout << "Saliendo del programa...\n";
                break;
            default:
                std::cout << "Opcion incorrecta.\n";
                pausar();
                break;
        }
    } while (opcion != 0);
}
