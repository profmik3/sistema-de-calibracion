#pragma once
#include "Fecha.h"
#include "Enums.h"

class OrdenDeTrabajo
{
    public:
        OrdenDeTrabajo();
        OrdenDeTrabajo(int numeroOrden, int idCliente, int idInstrumento, int legajoTecnico, int legajoAdmin,
                       Fecha fechaIngreso, Fecha fechaCierre, bool resultado, EstadoOrden estado, float importe, bool activo);

        int getNumeroOrden();
        int getIDCliente();
        int getIDInstrumento();
        int getLegajoTecnico();
        int getLegajoAdmin();
        Fecha getFechaIngreso();
        Fecha getFechaCierre();
        bool getResultado();
        EstadoOrden getEstado();
        float getImporte();
        bool getActivo();

        void setNumeroOrden(int numeroOrden);
        void setIDCliente(int idCliente);
        void setIDInstrumento(int idInstrumento);
        void setLegajoTecnico(int legajoTecnico);
        void setLegajoAdmin(int legajoAdmin);
        void setFechaIngreso(Fecha fechaIngreso);
        void setFechaCierre(Fecha fechaCierre);
        void setResultado(bool resultado);
        void setEstado(EstadoOrden estado);
        void setImporte(float importe);
        void setActivo(bool activo);

    protected:

    private:
        int _numeroOrden;
        int _idCliente;
        int _idInstrumento;
        int _legajoTecnico;
        int _legajoAdmin;
        Fecha _fechaIngreso;
        Fecha _fechaCierre;
        bool _resultado;
        EstadoOrden _estado;
        float _importe;
        bool _activo;
};
