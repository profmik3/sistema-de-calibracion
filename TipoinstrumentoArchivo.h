
#pragma once
#include <string>
#include "Tipoinstrumento.h"
#include "Enums.h"

class TipoInstrumentoArchivo
{
    public:
        TipoInstrumentoArchivo(std::string fileName = "tipos.dat");

        ArchivoError guardar(TipoInstrumento reg);
        TipoInstrumento leer(int index);
        ArchivoError leerTodos(TipoInstrumento reg[], int cant);
        ArchivoError actualizar(int index, TipoInstrumento reg);
        int buscarByID(int id);
        int getCantidadRegistros();
        int getNewID();
        std::string getLastError();
        void setFileName(std::string fileName);

    protected:

    private:
        std::string _fileName;
        std::string _errorMessage;
};
