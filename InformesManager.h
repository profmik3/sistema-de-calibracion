#pragma once
#include <string>
#include "OrdenDeTrabajoArchivo.h"
#include "FacturaArchivo.h"
#include "Fecha.h"

class InformesManager
{
    public:
        InformesManager();

        void instrumentosCalibrados(Fecha desde, Fecha hasta);
        void ordenesPorTecnico(Fecha desde, Fecha hasta);
        void resultadosCalibracion(Fecha desde, Fecha hasta);
        void facturacionPorPeriodo(Fecha desde, Fecha hasta);
        void presupuestosAceptadosVsRechazados(Fecha desde, Fecha hasta);

    protected:
        bool estaEnRango(Fecha fecha, Fecha desde, Fecha hasta);
        bool estaCalibrada(OrdenDeTrabajo orden);
        int cantidadDeMeses(Fecha desde, Fecha hasta);
        int indiceDeMes(Fecha fecha, Fecha desde);
        std::string nombreMes(int indice, Fecha desde, Fecha hasta);
        std::string formatearPorcentaje(float porcentaje);
        std::string formatearImporte(float importe);

    private:
        OrdenDeTrabajoArchivo _ordenArchivo;
        FacturaArchivo _facturaArchivo;
};
