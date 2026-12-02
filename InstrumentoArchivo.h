#pragma once
#include <string>
#include "Instrumento.h"
#include "Enums.h"

class InstrumentoArchivo
{
    public:
        InstrumentoArchivo(std::string fileName = "instrumentos.dat");

        ArchivoError guardar(Instrumento reg);
        Instrumento leer(int index);
        ArchivoError leerTodos(Instrumento reg[], int cant);
        ArchivoError actualizar(int index, Instrumento reg);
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
