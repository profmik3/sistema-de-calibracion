#include "OrdenesDeTrabajoMenu.h"
#include <iostream>

OrdenesDeTrabajoMenu::OrdenesDeTrabajoMenu() : Menu(12, "GESTION DE ORDENES DE TRABAJO")
{
    setItem(0, "Registrar Orden de Trabajo (presupuesto)");
    setItem(1, "Listar Ordenes de Trabajo");
    setItem(2, "Modificar Orden de Trabajo");
    setItem(3, "Eliminar Orden de Trabajo");
    setItem(4, "Aprobar Presupuesto");
    setItem(5, "Rechazar Presupuesto");
    setItem(6, "Iniciar Calibracion");
    setItem(7, "Finalizar Orden (cargar resultado)");
    setItem(8, "Listar Ordenes por Cliente");
    setItem(9, "Listar Ordenes por Estado");
    setItem(10, "Listar Ordenes por Tecnico");
    setItem(11, "Listar Ordenes por Rango de Fechas");
}

void OrdenesDeTrabajoMenu::run()
{
    int opcion;
    do
    {
        dibujarMenu();
        opcion = obtenerRespuesta();

        switch (opcion)
        {
            case 1:
                _ordenDeTrabajoManager.registrarOrdenDeTrabajo();
                break;
            case 2:
                _ordenDeTrabajoManager.listarOrdenesDeTrabajo();
                break;
            case 3:
                _ordenDeTrabajoManager.modificarOrdenDeTrabajo();
                break;
            case 4:
                _ordenDeTrabajoManager.eliminarOrdenDeTrabajo();
                break;
            case 5:
                _ordenDeTrabajoManager.aprobarPresupuesto();
                break;
            case 6:
                _ordenDeTrabajoManager.rechazarPresupuesto();
                break;
            case 7:
                _ordenDeTrabajoManager.iniciarCalibracion();
                break;
            case 8:
                _ordenDeTrabajoManager.finalizarOrden();
                break;
            case 9:
                _ordenDeTrabajoManager.listarPorCliente();
                break;
            case 10:
                _ordenDeTrabajoManager.listarPorEstado();
                break;
            case 11:
                _ordenDeTrabajoManager.listarPorTecnico();
                break;
            case 12:
                _ordenDeTrabajoManager.listarPorRangoFechas();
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
