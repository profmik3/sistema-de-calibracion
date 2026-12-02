
#include "Tipoinstrumento.h"
#include <cstring>

TipoInstrumento::TipoInstrumento()
{
    _idTipo = 0;
    strcpy(_nombre, "");
    _precioBase = 0.0f;
    _activo = true;
}

TipoInstrumento::TipoInstrumento(int idTipo, std::string nombre, float precioBase, bool activo)
{
    setIDTipo(idTipo);
    setNombre(nombre);
    setPrecioBase(precioBase);
    setActivo(activo);
}

int TipoInstrumento::getIDTipo() { return _idTipo; }
std::string TipoInstrumento::getNombre() { return _nombre; }
float TipoInstrumento::getPrecioBase() { return _precioBase; }
bool TipoInstrumento::getActivo() { return _activo; }

void TipoInstrumento::setIDTipo(int idTipo) { _idTipo = idTipo; }

void TipoInstrumento::setNombre(std::string nombre)
{
    strncpy(_nombre, nombre.c_str(), 29);
    _nombre[29] = '\0';
}

void TipoInstrumento::setPrecioBase(float precioBase) { _precioBase = precioBase; }
void TipoInstrumento::setActivo(bool activo) { _activo = activo; }
