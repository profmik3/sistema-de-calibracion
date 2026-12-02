#pragma once
#include <string>
#include "OrdenDeTrabajoArchivo.h"
#include "OrdenDeTrabajo.h"
#include "Fecha.h"

class OrdenesDeTrabajoManager
{
    public:
        OrdenesDeTrabajoManager();

        void registrarOrdenDeTrabajo();
        void listarOrdenesDeTrabajo();
        void modificarOrdenDeTrabajo();
        void eliminarOrdenDeTrabajo();

        void aprobarPresupuesto();
        void rechazarPresupuesto();
        void iniciarCalibracion();
        void finalizarOrden();

        void listarPorCliente();
        void listarPorEstado();
        void listarPorTecnico();
        void listarPorRangoFechas();

    protected:
        OrdenDeTrabajo crearOrdenDeTrabajo();
        void mostrarOrden(OrdenDeTrabajo reg);
        std::string estadoToString(EstadoOrden estado);
        int pedirEmpleado(std::string mensaje, RolEmpleado rol);
        void cambiarEstado(EstadoOrden estadoRequerido, EstadoOrden estadoNuevo, std::string titulo);

    private:
        OrdenDeTrabajoArchivo _ordenDeTrabajoArchivo;
};
