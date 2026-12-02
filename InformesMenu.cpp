#include "InformesMenu.h"
#include <iostream>

InformesMenu::InformesMenu() : Menu(5, "INFORMES")
{
    setItem(0, "Cantidad de instrumentos calibrados");
    setItem(1, "Rendimiento por tecnico");
    setItem(2, "Resultados de calibracion (aptos / no aptos)");
    setItem(3, "Facturacion por periodo");
    setItem(4, "Presupuestos aceptados vs rechazados");
}

// Todos los informes se piden con un rango Desde / Hasta
bool InformesMenu::pedirRango(Fecha &desde, Fecha &hasta)
{
    desde = Fecha::pedirFecha("INGRESE FECHA DESDE");
    hasta = Fecha::pedirFecha("INGRESE FECHA HASTA");

    if (desde.toInt() > hasta.toInt())
    {
        std::cout << "La fecha desde no puede ser posterior a la fecha hasta.\n";
        return false;
    }
    return true;
}

void InformesMenu::run()
{
    int opcion;
    Fecha desde, hasta;

    do
    {
        dibujarMenu();
        opcion = obtenerRespuesta();

        if (opcion >= 1 && opcion <= 5)
        {
            if (!pedirRango(desde, hasta))
            {
                pausar();
                continue;
            }
        }

        switch (opcion)
        {
            case 1:
                _informesManager.instrumentosCalibrados(desde, hasta);
                break;
            case 2:
                _informesManager.ordenesPorTecnico(desde, hasta);
                break;
            case 3:
                _informesManager.resultadosCalibracion(desde, hasta);
                break;
            case 4:
                _informesManager.facturacionPorPeriodo(desde, hasta);
                break;
            case 5:
                _informesManager.presupuestosAceptadosVsRechazados(desde, hasta);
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
