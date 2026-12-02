#pragma once
#include "Enums.h"

class Instrumento
{
    public:
        Instrumento();
        Instrumento(int idInstrumento, int idCliente, int idTipo, Magnitud magnitud, bool activo);

        int getIDInstrumento();
        int getIDCliente();
        int getIDTipo();
        Magnitud getMagnitud();
        bool getActivo();

        void setIDInstrumento(int idInstrumento);
        void setIDCliente(int idCliente);
        void setIDTipo(int idTipo);
        void setMagnitud(Magnitud magnitud);
        void setActivo(bool activo);

    protected:

    private:
        int _idInstrumento;
        int _idCliente;
        int _idTipo;
        Magnitud _magnitud;
        bool _activo;
};
