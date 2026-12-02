
#include "Direccion.h"
#include <cstring>

Direccion::Direccion()
{
    strcpy(_calle, "");
    _altura = 0;
    strcpy(_localidad, "");
}

Direccion::Direccion(std::string calle, int altura, std::string localidad)
{
    setCalle(calle);
    setAltura(altura);
    setLocalidad(localidad);
}

std::string Direccion::getCalle() { return _calle; }
int Direccion::getAltura() { return _altura; }
std::string Direccion::getLocalidad() { return _localidad; }

void Direccion::setCalle(std::string calle)
{
    strncpy(_calle, calle.c_str(), 39);
    _calle[39] = '\0';
}

void Direccion::setAltura(int altura) { _altura = altura; }

void Direccion::setLocalidad(std::string localidad)
{
    strncpy(_localidad, localidad.c_str(), 39);
    _localidad[39] = '\0';
}
