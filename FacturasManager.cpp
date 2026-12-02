#include "FacturasManager.h"
#include "OrdenDeTrabajoArchivo.h"
#include <iostream>

FacturasManager::FacturasManager()
{
}

// ===================== METODOS AUXILIARES =====================

void FacturasManager::mostrarFactura(Factura reg)
{
    std::cout << "Factura N: " << reg.getIDFactura()
              << " | Orden: " << reg.getNumeroOrden()
              << " | Cliente: " << reg.getIDCliente()
              << " | Emision: " << reg.getFechaEmision().toString()
              << " | Importe: $" << reg.getImporte()
              << " | Estado: " << (reg.getActivo() ? "Vigente" : "Anulada") << "\n";
}

// ===================== EMISION =====================

// Devuelve una factura con idFactura = 0 si la orden no se puede facturar
Factura FacturasManager::crearFactura()
{
    OrdenDeTrabajoArchivo archivoOrdenes;
    int numeroOrden;

    std::cout << "Numero de orden a facturar: ";
    std::cin >> numeroOrden;

    int posOrden = archivoOrdenes.buscarByID(numeroOrden);
    if (posOrden == -1)
    {
        std::cout << "No se encontro la orden ingresada.\n";
        return Factura();
    }

    OrdenDeTrabajo orden = archivoOrdenes.leer(posOrden);
    if (!orden.getActivo())
    {
        std::cout << "La orden esta dada de baja.\n";
        return Factura();
    }

    // Regla 2: se factura una sola vez
    if (orden.getEstado() == EstadoOrden::Facturada)
    {
        std::cout << "La orden ya fue facturada.\n";
        return Factura();
    }

    // Regla 1: solo se factura una orden Finalizada
    if (orden.getEstado() != EstadoOrden::Finalizada)
    {
        std::cout << "Solo se pueden facturar ordenes Finalizadas.\n";
        return Factura();
    }

    std::cout << "Cliente: " << orden.getIDCliente() << " | Importe: $" << orden.getImporte() << "\n";

    // La factura no puede emitirse antes del cierre de la orden
    Fecha fechaEmision = Fecha::pedirFecha("Fecha de emision");
    while (fechaEmision.toInt() < orden.getFechaCierre().toInt())
    {
        std::cout << "La fecha de emision no puede ser anterior al cierre de la orden ("
                  << orden.getFechaCierre().toString() << ").\n";
        fechaEmision = Fecha::pedirFecha("Fecha de emision");
    }

    int id = _facturaArchivo.getNewID();
    return Factura(id, numeroOrden, orden.getIDCliente(), fechaEmision, orden.getImporte(), true);
}

void FacturasManager::registrarFactura()
{
    std::cout << "\n--- EMITIR FACTURA ---\n";
    Factura nueva = crearFactura();

    if (nueva.getIDFactura() == 0)
    {
        std::cout << "No se emitio la factura.\n";
        return;
    }

    if (_facturaArchivo.guardar(nueva) != ArchivoError::Ok)
    {
        std::cout << "Error: " << _facturaArchivo.getLastError() << "\n";
        return;
    }

    // La orden pasa a Facturada
    OrdenDeTrabajoArchivo archivoOrdenes;
    int posOrden = archivoOrdenes.buscarByID(nueva.getNumeroOrden());
    OrdenDeTrabajo orden = archivoOrdenes.leer(posOrden);
    orden.setEstado(EstadoOrden::Facturada);

    if (archivoOrdenes.actualizar(posOrden, orden) == ArchivoError::Ok)
    {
        std::cout << "Factura emitida con exito. Numero: " << nueva.getIDFactura() << "\n";
    }
    else
    {
        std::cout << "La factura se guardo pero no se pudo actualizar la orden: "
                  << archivoOrdenes.getLastError() << "\n";
    }
}

// ===================== ABM =====================

void FacturasManager::listarFacturas()
{
    std::cout << "\n--- LISTADO DE FACTURAS (POR FECHA DE EMISION) ---\n";
    int cant = _facturaArchivo.getCantidadRegistros();
    if (cant == 0)
    {
        std::cout << "No hay facturas registradas.\n";
        return;
    }

    Factura* vec = new Factura[cant];
    _facturaArchivo.leerTodos(vec, cant);

    // Ordenamiento cronologico por fecha de emision (burbuja)
    for (int i = 0; i < cant - 1; i++)
    {
        for (int j = 0; j < cant - i - 1; j++)
        {
            if (vec[j].getFechaEmision().toInt() > vec[j + 1].getFechaEmision().toInt())
            {
                Factura aux = vec[j];
                vec[j] = vec[j + 1];
                vec[j + 1] = aux;
            }
        }
    }

    // Se muestran tambien las anuladas, porque una factura anulada sigue siendo un comprobante
    for (int i = 0; i < cant; i++)
    {
        mostrarFactura(vec[i]);
    }

    delete[] vec;
}

void FacturasManager::modificarFactura()
{
    int id;
    std::cout << "\n--- MODIFICAR FACTURA ---\n";
    std::cout << "Ingrese numero de factura a modificar: ";
    std::cin >> id;

    int pos = _facturaArchivo.buscarByID(id);
    if (pos == -1)
    {
        std::cout << "No se encontro la factura ingresada.\n";
        return;
    }

    Factura reg = _facturaArchivo.leer(pos);
    if (!reg.getActivo())
    {
        std::cout << "La factura esta anulada y no se puede modificar.\n";
        return;
    }

    // Importe, cliente y orden salen de la orden: solo se corrige la fecha de emision
    OrdenDeTrabajoArchivo archivoOrdenes;
    int posOrden = archivoOrdenes.buscarByID(reg.getNumeroOrden());
    if (posOrden == -1)
    {
        std::cout << "No se encontro la orden asociada a la factura.\n";
        return;
    }
    OrdenDeTrabajo orden = archivoOrdenes.leer(posOrden);

    std::cout << "Fecha de emision actual: " << reg.getFechaEmision().toString() << "\n";
    Fecha nuevaFecha = Fecha::pedirFecha("Nueva fecha de emision");
    while (nuevaFecha.toInt() < orden.getFechaCierre().toInt())
    {
        std::cout << "La fecha de emision no puede ser anterior al cierre de la orden ("
                  << orden.getFechaCierre().toString() << ").\n";
        nuevaFecha = Fecha::pedirFecha("Nueva fecha de emision");
    }

    reg.setFechaEmision(nuevaFecha);

    if (_facturaArchivo.actualizar(pos, reg) == ArchivoError::Ok)
    {
        std::cout << "Factura modificada con exito.\n";
    }
    else
    {
        std::cout << "Error: " << _facturaArchivo.getLastError() << "\n";
    }
}

// En una factura, la baja logica es la anulacion: se delega para no duplicar la regla
void FacturasManager::eliminarFactura()
{
    anularFactura();
}

void FacturasManager::anularFactura()
{
    int id;
    std::cout << "\n--- ANULAR FACTURA ---\n";
    std::cout << "Ingrese numero de factura a anular: ";
    std::cin >> id;

    int pos = _facturaArchivo.buscarByID(id);
    if (pos == -1)
    {
        std::cout << "No se encontro la factura ingresada.\n";
        return;
    }

    Factura reg = _facturaArchivo.leer(pos);
    if (!reg.getActivo())
    {
        std::cout << "La factura ya estaba anulada.\n";
        return;
    }

    reg.setActivo(false);

    if (_facturaArchivo.actualizar(pos, reg) != ArchivoError::Ok)
    {
        std::cout << "Error: " << _facturaArchivo.getLastError() << "\n";
        return;
    }

    // La orden vuelve a Finalizada para poder facturarse de nuevo
    OrdenDeTrabajoArchivo archivoOrdenes;
    int posOrden = archivoOrdenes.buscarByID(reg.getNumeroOrden());
    if (posOrden != -1)
    {
        OrdenDeTrabajo orden = archivoOrdenes.leer(posOrden);
        orden.setEstado(EstadoOrden::Finalizada);
        archivoOrdenes.actualizar(posOrden, orden);
    }

    std::cout << "Factura anulada. La orden " << reg.getNumeroOrden() << " volvio a estado Finalizada.\n";
}

// ===================== LISTADOS =====================

void FacturasManager::listarPorCliente()
{
    int idCliente;
    std::cout << "\n--- FACTURAS POR CLIENTE ---\n";
    std::cout << "Ingrese ID del cliente: ";
    std::cin >> idCliente;

    int cant = _facturaArchivo.getCantidadRegistros();
    int encontradas = 0;
    float total = 0;

    for (int i = 0; i < cant; i++)
    {
        Factura reg = _facturaArchivo.leer(i);
        if (reg.getActivo() && reg.getIDCliente() == idCliente)
        {
            mostrarFactura(reg);
            encontradas++;
            total += reg.getImporte();
        }
    }

    std::cout << "Facturas vigentes del cliente: " << encontradas << " | Total facturado: $" << total << "\n";
}

void FacturasManager::listarPorRangoFechas()
{
    std::cout << "\n--- FACTURAS POR RANGO DE FECHAS ---\n";
    Fecha desde = Fecha::pedirFecha("Fecha desde");
    Fecha hasta = Fecha::pedirFecha("Fecha hasta");

    if (desde.toInt() > hasta.toInt())
    {
        std::cout << "La fecha desde no puede ser posterior a la fecha hasta.\n";
        return;
    }

    int cant = _facturaArchivo.getCantidadRegistros();
    int encontradas = 0;
    float total = 0;

    for (int i = 0; i < cant; i++)
    {
        Factura reg = _facturaArchivo.leer(i);
        int fechaEmision = reg.getFechaEmision().toInt();

        if (reg.getActivo() && fechaEmision >= desde.toInt() && fechaEmision <= hasta.toInt())
        {
            mostrarFactura(reg);
            encontradas++;
            total += reg.getImporte();
        }
    }

    std::cout << "Facturas vigentes en el periodo: " << encontradas << " | Total facturado: $" << total << "\n";
}
