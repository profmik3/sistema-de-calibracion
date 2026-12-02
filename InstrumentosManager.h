#pragma once
#include <string>
#include "InstrumentoArchivo.h"
#include "Instrumento.h"

class InstrumentosManager
{
    public:
        InstrumentosManager();

        void registrarInstrumento();
        void listarInstrumentos();
        void modificarInstrumento();
        void eliminarInstrumento();
        void consultarPorID();
        void listarPorTipo();

    protected:
        Instrumento crearInstrumento();
        void mostrarInstrumento(Instrumento reg);
        std::string magnitudToString(Magnitud magnitud);
        Magnitud pedirMagnitud();
        bool existeCliente(int idCliente);
        bool existeTipo(int idTipo);

    private:
        InstrumentoArchivo _instrumentoArchivo;
};
