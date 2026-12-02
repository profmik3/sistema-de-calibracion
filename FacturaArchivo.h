#pragma once
#include <string>
#include "Factura.h"
#include "Enums.h"

class FacturaArchivo
{
    public:
        FacturaArchivo(std::string fileName = "facturas.dat");

        ArchivoError guardar(Factura reg);
        Factura leer(int index);
        ArchivoError leerTodos(Factura reg[], int cant);
        ArchivoError actualizar(int index, Factura reg);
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
