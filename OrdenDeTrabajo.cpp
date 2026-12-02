#include "OrdenDeTrabajo.h"

OrdenDeTrabajo::OrdenDeTrabajo()
{
    _numeroOrden = 0;
    _idCliente = 0;
    _idInstrumento = 0;
    _legajoTecnico = 0;
    _legajoAdmin = 0;
    _fechaIngreso = Fecha();
    _fechaCierre = Fecha();
    _resultado = false;
    _estado = EstadoOrden::Presupuestada;
    _importe = 0.0f;
    _activo = true;
}

OrdenDeTrabajo::OrdenDeTrabajo(int numeroOrden, int idCliente, int idInstrumento, int legajoTecnico, int legajoAdmin,
                               Fecha fechaIngreso, Fecha fechaCierre, bool resultado, EstadoOrden estado, float importe, bool activo)
{
    setNumeroOrden(numeroOrden);
    setIDCliente(idCliente);
    setIDInstrumento(idInstrumento);
    setLegajoTecnico(legajoTecnico);
    setLegajoAdmin(legajoAdmin);
    setFechaIngreso(fechaIngreso);
    setFechaCierre(fechaCierre);
    setResultado(resultado);
    setEstado(estado);
    setImporte(importe);
    setActivo(activo);
}

int OrdenDeTrabajo::getNumeroOrden() { return _numeroOrden; }
int OrdenDeTrabajo::getIDCliente() { return _idCliente; }
int OrdenDeTrabajo::getIDInstrumento() { return _idInstrumento; }
int OrdenDeTrabajo::getLegajoTecnico() { return _legajoTecnico; }
int OrdenDeTrabajo::getLegajoAdmin() { return _legajoAdmin; }
Fecha OrdenDeTrabajo::getFechaIngreso() { return _fechaIngreso; }
Fecha OrdenDeTrabajo::getFechaCierre() { return _fechaCierre; }
bool OrdenDeTrabajo::getResultado() { return _resultado; }
EstadoOrden OrdenDeTrabajo::getEstado() { return _estado; }
float OrdenDeTrabajo::getImporte() { return _importe; }
bool OrdenDeTrabajo::getActivo() { return _activo; }

void OrdenDeTrabajo::setNumeroOrden(int numeroOrden) { _numeroOrden = numeroOrden; }
void OrdenDeTrabajo::setIDCliente(int idCliente) { _idCliente = idCliente; }
void OrdenDeTrabajo::setIDInstrumento(int idInstrumento) { _idInstrumento = idInstrumento; }
void OrdenDeTrabajo::setLegajoTecnico(int legajoTecnico) { _legajoTecnico = legajoTecnico; }
void OrdenDeTrabajo::setLegajoAdmin(int legajoAdmin) { _legajoAdmin = legajoAdmin; }
void OrdenDeTrabajo::setFechaIngreso(Fecha fechaIngreso) { _fechaIngreso = fechaIngreso; }
void OrdenDeTrabajo::setFechaCierre(Fecha fechaCierre) { _fechaCierre = fechaCierre; }
void OrdenDeTrabajo::setResultado(bool resultado) { _resultado = resultado; }
void OrdenDeTrabajo::setEstado(EstadoOrden estado) { _estado = estado; }
void OrdenDeTrabajo::setImporte(float importe) { _importe = importe; }
void OrdenDeTrabajo::setActivo(bool activo) { _activo = activo; }
