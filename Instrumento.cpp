#include "Instrumento.h"

Instrumento::Instrumento()
{
    _idInstrumento = 0;
    _idCliente = 0;
    _idTipo = 0;
    _magnitud = Magnitud::Presion;
    _activo = true;
}

Instrumento::Instrumento(int idInstrumento, int idCliente, int idTipo, Magnitud magnitud, bool activo)
{
    setIDInstrumento(idInstrumento);
    setIDCliente(idCliente);
    setIDTipo(idTipo);
    setMagnitud(magnitud);
    setActivo(activo);
}

int Instrumento::getIDInstrumento() { return _idInstrumento; }
int Instrumento::getIDCliente() { return _idCliente; }
int Instrumento::getIDTipo() { return _idTipo; }
Magnitud Instrumento::getMagnitud() { return _magnitud; }
bool Instrumento::getActivo() { return _activo; }

void Instrumento::setIDInstrumento(int idInstrumento) { _idInstrumento = idInstrumento; }
void Instrumento::setIDCliente(int idCliente) { _idCliente = idCliente; }
void Instrumento::setIDTipo(int idTipo) { _idTipo = idTipo; }
void Instrumento::setMagnitud(Magnitud magnitud) { _magnitud = magnitud; }
void Instrumento::setActivo(bool activo) { _activo = activo; }
