
#include "Cliente.h"
#include <cstring>

Cliente::Cliente()
{
    _idCliente = 0;
    strcpy(_nombre, "");
    strcpy(_apellido, "");
    strcpy(_razonSocial, "");
    strcpy(_cuit, "");
    _direccion = Direccion();
    strcpy(_telefono, "");
    strcpy(_email, "");
    _activo = true;
}

Cliente::Cliente(int idCliente, std::string nombre, std::string apellido, std::string razonSocial, std::string cuit, Direccion direccion, std::string telefono, std::string email, bool activo)
{
    setIDCliente(idCliente);
    setNombre(nombre);
    setApellido(apellido);
    setRazonSocial(razonSocial);
    setCuit(cuit);
    setDireccion(direccion);
    setTelefono(telefono);
    setEmail(email);
    setActivo(activo);
}

int Cliente::getIDCliente() { return _idCliente; }
std::string Cliente::getNombre() { return _nombre; }
std::string Cliente::getApellido() { return _apellido; }
std::string Cliente::getRazonSocial() { return _razonSocial; }
std::string Cliente::getCuit() { return _cuit; }
Direccion Cliente::getDireccion() { return _direccion; }
std::string Cliente::getTelefono() { return _telefono; }
std::string Cliente::getEmail() { return _email; }
bool Cliente::getActivo() { return _activo; }

void Cliente::setIDCliente(int idCliente) { _idCliente = idCliente; }

void Cliente::setNombre(std::string nombre)
{
    strncpy(_nombre, nombre.c_str(), 39);
    _nombre[39] = '\0';
}

void Cliente::setApellido(std::string apellido)
{
    strncpy(_apellido, apellido.c_str(), 39);
    _apellido[39] = '\0';
}

void Cliente::setRazonSocial(std::string razonSocial)
{
    strncpy(_razonSocial, razonSocial.c_str(), 49);
    _razonSocial[49] = '\0';
}

void Cliente::setCuit(std::string cuit)
{
    strncpy(_cuit, cuit.c_str(), 13);
    _cuit[13] = '\0';
}

void Cliente::setDireccion(Direccion direccion) { _direccion = direccion; }

void Cliente::setTelefono(std::string telefono)
{
    strncpy(_telefono, telefono.c_str(), 14);
    _telefono[14] = '\0';
}

void Cliente::setEmail(std::string email)
{
    strncpy(_email, email.c_str(), 39);
    _email[39] = '\0';
}

void Cliente::setActivo(bool activo) { _activo = activo; }
