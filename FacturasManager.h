#pragma once
#include <string>
#include "FacturaArchivo.h"
#include "Factura.h"
#include "Fecha.h"

class FacturasManager
{
    public:
        FacturasManager();

        void registrarFactura();
        void listarFacturas();
        void modificarFactura();
        void eliminarFactura();
        void anularFactura();
        void listarPorCliente();
        void listarPorRangoFechas();

    protected:
        Factura crearFactura();
        void mostrarFactura(Factura reg);

    private:
        FacturaArchivo _facturaArchivo;
};
