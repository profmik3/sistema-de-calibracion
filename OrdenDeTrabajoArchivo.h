#pragma once
#include <string>
#include "OrdenDeTrabajo.h"
#include "Enums.h"

class OrdenDeTrabajoArchivo
{
    public:
        OrdenDeTrabajoArchivo(std::string fileName = "ordenes.dat");

        ArchivoError guardar(OrdenDeTrabajo reg);
        OrdenDeTrabajo leer(int index);
        ArchivoError leerTodos(OrdenDeTrabajo reg[], int cant);
        ArchivoError actualizar(int index, OrdenDeTrabajo reg);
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
