#pragma once
#include "Fecha.h"

class Factura
{
    public:
        Factura();
        Factura(int idFactura, int numeroOrden, int idCliente, Fecha fechaEmision, float importe, bool activo);

        int getIDFactura();
        int getNumeroOrden();
        int getIDCliente();
        Fecha getFechaEmision();
        float getImporte();
        bool getActivo();

        void setIDFactura(int idFactura);
        void setNumeroOrden(int numeroOrden);
        void setIDCliente(int idCliente);
        void setFechaEmision(Fecha fechaEmision);
        void setImporte(float importe);
        void setActivo(bool activo);

    protected:

    private:
        int _idFactura;
        int _numeroOrden;
        int _idCliente;
        Fecha _fechaEmision;
        float _importe;
        bool _activo;
};
