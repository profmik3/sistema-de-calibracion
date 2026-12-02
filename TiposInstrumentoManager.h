#pragma once
#include "TipoinstrumentoArchivo.h"
#include "Tipoinstrumento.h"

class TiposInstrumentoManager
{
    public:
        TiposInstrumentoManager();

        void registrarTipoInstrumento();
        void listarTiposInstrumento();
        void modificarTipoInstrumento();
        void eliminarTipoInstrumento();

    protected:
        TipoInstrumento crearTipoInstrumento();

    private:
        TipoInstrumentoArchivo _tipoInstrumentoArchivo;
};
