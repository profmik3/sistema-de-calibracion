
#pragma once
#include <string>
#include "Enums.h"

class Empleado
{
    public:
        Empleado();
        Empleado(int legajo, RolEmpleado rol, std::string nombre, std::string email, std::string telefono, bool activo);

        int getLegajo();
        RolEmpleado getRol();
        std::string getNombre();
        std::string getEmail();
        std::string getTelefono();
        bool getActivo();

        void setLegajo(int legajo);
        void setRol(RolEmpleado rol);
        void setNombre(std::string nombre);
        void setEmail(std::string email);
        void setTelefono(std::string telefono);
        void setActivo(bool activo);

    protected:

    private:
        int _legajo;
        RolEmpleado _rol;
        char _nombre[40];
        char _email[40];
        char _telefono[15];
        bool _activo;
};
