
#pragma once
#include <string>
#include "Empleado.h"
#include "Enums.h"

class EmpleadoArchivo
{
    public:
        EmpleadoArchivo(std::string fileName = "empleados.dat");

        ArchivoError guardar(Empleado reg);
        Empleado leer(int index);
        ArchivoError leerTodos(Empleado reg[], int cant);
        ArchivoError actualizar(int index, Empleado reg);
        int buscarByID(int legajo);
        int getCantidadRegistros();
        int getNewID();
        std::string getLastError();
        void setFileName(std::string fileName);

    protected:

    private:
        std::string _fileName;
        std::string _errorMessage;
};
