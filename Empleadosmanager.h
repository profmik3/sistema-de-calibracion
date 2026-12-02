
#pragma once
#include "Empleadoarchivo.h"
#include "Empleado.h"

class EmpleadosManager
{
    public:
        EmpleadosManager();

        void registrarEmpleado();
        void listarEmpleados();
        void modificarEmpleado();
        void eliminarEmpleado();

    protected:
        Empleado crearEmpleado();

    private:
        EmpleadoArchivo _empleadoArchivo;
};
