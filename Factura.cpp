#include "Factura.h"

Factura::Factura()
{
    _idFactura = 0;
    _numeroOrden = 0;
    _idCliente = 0;
    _fechaEmision = Fecha();
    _importe = 0.0f;
    _activo = true;
}

Factura::Factura(int idFactura, int numeroOrden, int idCliente, Fecha fechaEmision, float importe, bool activo)
{
    setIDFactura(idFactura);
    setNumeroOrden(numeroOrden);
    setIDCliente(idCliente);
    setFechaEmision(fechaEmision);
    setImporte(importe);
    setActivo(activo);
}

int Factura::getIDFactura() { return _idFactura; }
int Factura::getNumeroOrden() { return _numeroOrden; }
int Factura::getIDCliente() { return _idCliente; }
Fecha Factura::getFechaEmision() { return _fechaEmision; }
float Factura::getImporte() { return _importe; }
bool Factura::getActivo() { return _activo; }

void Factura::setIDFactura(int idFactura) { _idFactura = idFactura; }
void Factura::setNumeroOrden(int numeroOrden) { _numeroOrden = numeroOrden; }
void Factura::setIDCliente(int idCliente) { _idCliente = idCliente; }
void Factura::setFechaEmision(Fecha fechaEmision) { _fechaEmision = fechaEmision; }
void Factura::setImporte(float importe) { _importe = importe; }
void Factura::setActivo(bool activo) { _activo = activo; }
