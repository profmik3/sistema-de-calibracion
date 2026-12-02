#include "FacturasMenu.h"
#include <iostream>

FacturasMenu::FacturasMenu() : Menu(6, "GESTION DE FACTURAS")
{
    setItem(0, "Emitir Factura");
    setItem(1, "Listar Facturas");
    setItem(2, "Modificar Factura (fecha de emision)");
    setItem(3, "Anular Factura");
    setItem(4, "Listar Facturas por Cliente");
    setItem(5, "Listar Facturas por Rango de Fechas");
}

void FacturasMenu::run()
{
    int opcion;
    do
    {
        dibujarMenu();
        opcion = obtenerRespuesta();

        switch (opcion)
        {
            case 1:
                _facturaManager.registrarFactura();
                break;
            case 2:
                _facturaManager.listarFacturas();
                break;
            case 3:
                _facturaManager.modificarFactura();
                break;
            case 4:
                _facturaManager.anularFactura();
                break;
            case 5:
                _facturaManager.listarPorCliente();
                break;
            case 6:
                _facturaManager.listarPorRangoFechas();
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
