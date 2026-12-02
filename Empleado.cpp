
#include "Empleado.h"
#include <cstring>

Empleado::Empleado()
{
    _legajo = 0;
    _rol = RolEmpleado::Tecnico;
    strcpy(_nombre, "");
    strcpy(_email, "");
    strcpy(_telefono, "");
    _activo = true;
}

Empleado::Empleado(int legajo, RolEmpleado rol, std::string nombre, std::string email, std::string telefono, bool activo)
{
    setLegajo(legajo);
    setRol(rol);
    setNombre(nombre);
    setEmail(email);
    setTelefono(telefono);
    setActivo(activo);
}

int Empleado::getLegajo() { return _legajo; }
RolEmpleado Empleado::getRol() { return _rol; }
std::string Empleado::getNombre() { return _nombre; }
std::string Empleado::getEmail() { return _email; }
std::string Empleado::getTelefono() { return _telefono; }
bool Empleado::getActivo() { return _activo; }

void Empleado::setLegajo(int legajo) { _legajo = legajo; }
void Empleado::setRol(RolEmpleado rol) { _rol = rol; }

void Empleado::setNombre(std::string nombre)
{
    strncpy(_nombre, nombre.c_str(), 39);
    _nombre[39] = '\0';
}

void Empleado::setEmail(std::string email)
{
    strncpy(_email, email.c_str(), 39);
    _email[39] = '\0';
}

void Empleado::setTelefono(std::string telefono)
{
    strncpy(_telefono, telefono.c_str(), 14);
    _telefono[14] = '\0';
}

void Empleado::setActivo(bool activo) { _activo = activo; }
