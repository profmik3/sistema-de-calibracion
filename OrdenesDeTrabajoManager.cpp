#include "OrdenesDeTrabajoManager.h"
#include "InstrumentoArchivo.h"
#include "TipoinstrumentoArchivo.h"
#include "Empleadoarchivo.h"
#include <iostream>

OrdenesDeTrabajoManager::OrdenesDeTrabajoManager()
{
}

// ===================== METODOS AUXILIARES =====================

std::string OrdenesDeTrabajoManager::estadoToString(EstadoOrden estado)
{
    switch (estado)
    {
        case EstadoOrden::Presupuestada:
            return "Presupuestada";
        case EstadoOrden::Aprobada:
            return "Aprobada";
        case EstadoOrden::PresupuestoRechazado:
            return "Presupuesto rechazado";
        case EstadoOrden::EnCalibracion:
            return "En calibracion";
        case EstadoOrden::Finalizada:
            return "Finalizada";
        case EstadoOrden::Facturada:
            return "Facturada";
    }
    return "Desconocido";
}

// Pide un legajo hasta que corresponda a un empleado activo con el rol indicado
int OrdenesDeTrabajoManager::pedirEmpleado(std::string mensaje, RolEmpleado rol)
{
    EmpleadoArchivo archivoEmpleados;
    int legajo;
    bool valido = false;

    do
    {
        std::cout << mensaje;
        std::cin >> legajo;

        int pos = archivoEmpleados.buscarByID(legajo);
        if (pos == -1)
        {
            std::cout << "No existe un empleado con ese legajo.\n";
        }
        else
        {
            Empleado emp = archivoEmpleados.leer(pos);
            if (!emp.getActivo())
            {
                std::cout << "El empleado esta dado de baja.\n";
            }
            else if (emp.getRol() != rol)
            {
                std::cout << "El empleado no tiene el rol requerido.\n";
            }
            else
            {
                valido = true;
            }
        }
    } while (!valido);

    return legajo;
}

void OrdenesDeTrabajoManager::mostrarOrden(OrdenDeTrabajo reg)
{
    std::cout << "Orden N: " << reg.getNumeroOrden()
              << " | Cliente: " << reg.getIDCliente()
              << " | Instrumento: " << reg.getIDInstrumento()
              << " | Tecnico: " << reg.getLegajoTecnico()
              << " | Admin: " << reg.getLegajoAdmin()
              << " | Ingreso: " << reg.getFechaIngreso().toString()
              << " | Cierre: " << reg.getFechaCierre().toString()
              << " | Estado: " << estadoToString(reg.getEstado())
              << " | Importe: $" << reg.getImporte();

    if (reg.getEstado() == EstadoOrden::Finalizada || reg.getEstado() == EstadoOrden::Facturada)
    {
        std::cout << " | Resultado: " << (reg.getResultado() ? "Apto" : "No apto");
    }

    std::cout << "\n";
}

// Pasa una orden de un estado a otro, solo si esta en el estado requerido
void OrdenesDeTrabajoManager::cambiarEstado(EstadoOrden estadoRequerido, EstadoOrden estadoNuevo, std::string titulo)
{
    int numero;
    std::cout << "\n--- " << titulo << " ---\n";
    std::cout << "Ingrese numero de orden: ";
    std::cin >> numero;

    int pos = _ordenDeTrabajoArchivo.buscarByID(numero);
    if (pos == -1)
    {
        std::cout << "No se encontro la orden ingresada.\n";
        return;
    }

    OrdenDeTrabajo reg = _ordenDeTrabajoArchivo.leer(pos);
    if (!reg.getActivo())
    {
        std::cout << "La orden esta dada de baja.\n";
        return;
    }

    if (reg.getEstado() != estadoRequerido)
    {
        std::cout << "Operacion no permitida. La orden esta " << estadoToString(reg.getEstado())
                  << " y debe estar " << estadoToString(estadoRequerido) << ".\n";
        return;
    }

    reg.setEstado(estadoNuevo);

    if (_ordenDeTrabajoArchivo.actualizar(pos, reg) == ArchivoError::Ok)
    {
        std::cout << "La orden " << numero << " paso a estado: " << estadoToString(estadoNuevo) << "\n";
    }
    else
    {
        std::cout << "Error: " << _ordenDeTrabajoArchivo.getLastError() << "\n";
    }
}

// ===================== ABM =====================

OrdenDeTrabajo OrdenesDeTrabajoManager::crearOrdenDeTrabajo()
{
    InstrumentoArchivo archivoInstrumentos;
    TipoInstrumentoArchivo archivoTipos;

    int idInstrumento;
    int posInstrumento;
    Instrumento instrumento;

    // El instrumento debe existir y estar activo
    do
    {
        std::cout << "ID del instrumento a calibrar: ";
        std::cin >> idInstrumento;

        posInstrumento = archivoInstrumentos.buscarByID(idInstrumento);
        if (posInstrumento != -1)
        {
            instrumento = archivoInstrumentos.leer(posInstrumento);
        }

        if (posInstrumento == -1 || !instrumento.getActivo())
        {
            std::cout << "El instrumento no existe o esta dado de baja.\n";
        }
    } while (posInstrumento == -1 || !instrumento.getActivo());

    // El cliente de la orden es el duenio del instrumento
    int idCliente = instrumento.getIDCliente();
    std::cout << "Cliente de la orden (duenio del instrumento): " << idCliente << "\n";

    // El importe sale del precio base del tipo de instrumento
    float importe = 0;
    int posTipo = archivoTipos.buscarByID(instrumento.getIDTipo());
    if (posTipo != -1)
    {
        importe = archivoTipos.leer(posTipo).getPrecioBase();
    }
    std::cout << "Importe presupuestado (precio base del tipo): $" << importe << "\n";

    int legajoTecnico = pedirEmpleado("Legajo del tecnico asignado: ", RolEmpleado::Tecnico);
    int legajoAdmin = pedirEmpleado("Legajo del administrativo: ", RolEmpleado::Administrativo);

    Fecha fechaIngreso = Fecha::pedirFecha("Fecha de ingreso");

    int numero = _ordenDeTrabajoArchivo.getNewID();

    // Toda orden nace Presupuestada, sin fecha de cierre ni resultado
    return OrdenDeTrabajo(numero, idCliente, idInstrumento, legajoTecnico, legajoAdmin,
                          fechaIngreso, Fecha(), false, EstadoOrden::Presupuestada, importe, true);
}

void OrdenesDeTrabajoManager::registrarOrdenDeTrabajo()
{
    std::cout << "\n--- REGISTRAR ORDEN DE TRABAJO ---\n";
    OrdenDeTrabajo nueva = crearOrdenDeTrabajo();

    if (_ordenDeTrabajoArchivo.guardar(nueva) == ArchivoError::Ok)
    {
        std::cout << "Orden registrada con exito. Numero: " << nueva.getNumeroOrden()
                  << " (estado: Presupuestada)\n";
    }
    else
    {
        std::cout << "Error: " << _ordenDeTrabajoArchivo.getLastError() << "\n";
    }
}

void OrdenesDeTrabajoManager::listarOrdenesDeTrabajo()
{
    std::cout << "\n--- LISTADO DE ORDENES DE TRABAJO (POR FECHA DE INGRESO) ---\n";
    int cant = _ordenDeTrabajoArchivo.getCantidadRegistros();
    if (cant == 0)
    {
        std::cout << "No hay ordenes registradas.\n";
        return;
    }

    OrdenDeTrabajo* vec = new OrdenDeTrabajo[cant];
    _ordenDeTrabajoArchivo.leerTodos(vec, cant);

    // Ordenamiento cronologico por fecha de ingreso (burbuja)
    for (int i = 0; i < cant - 1; i++)
    {
        for (int j = 0; j < cant - i - 1; j++)
        {
            if (vec[j].getFechaIngreso().toInt() > vec[j + 1].getFechaIngreso().toInt())
            {
                OrdenDeTrabajo aux = vec[j];
                vec[j] = vec[j + 1];
                vec[j + 1] = aux;
            }
        }
    }

    int mostradas = 0;
    for (int i = 0; i < cant; i++)
    {
        if (vec[i].getActivo())
        {
            mostrarOrden(vec[i]);
            mostradas++;
        }
    }

    if (mostradas == 0)
    {
        std::cout << "No hay ordenes activas.\n";
    }

    delete[] vec;
}

void OrdenesDeTrabajoManager::modificarOrdenDeTrabajo()
{
    int numero;
    std::cout << "\n--- MODIFICAR ORDEN DE TRABAJO ---\n";
    std::cout << "Ingrese numero de orden a modificar: ";
    std::cin >> numero;

    int pos = _ordenDeTrabajoArchivo.buscarByID(numero);
    if (pos == -1)
    {
        std::cout << "No se encontro la orden ingresada.\n";
        return;
    }

    OrdenDeTrabajo reg = _ordenDeTrabajoArchivo.leer(pos);
    if (!reg.getActivo())
    {
        std::cout << "La orden esta dada de baja.\n";
        return;
    }

    // Una orden cerrada (finalizada, facturada o rechazada) ya no se modifica
    EstadoOrden estado = reg.getEstado();
    if (estado == EstadoOrden::Finalizada || estado == EstadoOrden::Facturada || estado == EstadoOrden::PresupuestoRechazado)
    {
        std::cout << "No se puede modificar una orden en estado " << estadoToString(estado) << ".\n";
        return;
    }

    std::cout << "Tecnico actual: " << reg.getLegajoTecnico() << "\n";
    int nuevoTecnico = pedirEmpleado("Nuevo legajo del tecnico: ", RolEmpleado::Tecnico);

    std::cout << "Administrativo actual: " << reg.getLegajoAdmin() << "\n";
    int nuevoAdmin = pedirEmpleado("Nuevo legajo del administrativo: ", RolEmpleado::Administrativo);

    reg.setLegajoTecnico(nuevoTecnico);
    reg.setLegajoAdmin(nuevoAdmin);

    // El importe solo se puede ajustar mientras es un presupuesto
    if (estado == EstadoOrden::Presupuestada)
    {
        float nuevoImporte;
        std::cout << "Nuevo importe (actual: $" << reg.getImporte() << "): $";
        std::cin >> nuevoImporte;
        reg.setImporte(nuevoImporte);
    }

    if (_ordenDeTrabajoArchivo.actualizar(pos, reg) == ArchivoError::Ok)
    {
        std::cout << "Orden modificada con exito.\n";
    }
    else
    {
        std::cout << "Error: " << _ordenDeTrabajoArchivo.getLastError() << "\n";
    }
}

void OrdenesDeTrabajoManager::eliminarOrdenDeTrabajo()
{
    int numero;
    std::cout << "\n--- ELIMINAR ORDEN DE TRABAJO ---\n";
    std::cout << "Ingrese numero de orden a eliminar: ";
    std::cin >> numero;

    int pos = _ordenDeTrabajoArchivo.buscarByID(numero);
    if (pos == -1)
    {
        std::cout << "No se encontro la orden ingresada.\n";
        return;
    }

    OrdenDeTrabajo reg = _ordenDeTrabajoArchivo.leer(pos);

    // Una orden facturada tiene una factura asociada: primero hay que anular la factura
    if (reg.getEstado() == EstadoOrden::Facturada)
    {
        std::cout << "La orden esta facturada. Anule primero la factura.\n";
        return;
    }

    reg.setActivo(false);

    if (_ordenDeTrabajoArchivo.actualizar(pos, reg) == ArchivoError::Ok)
    {
        std::cout << "Orden eliminada (baja logica) con exito.\n";
    }
    else
    {
        std::cout << "Error: " << _ordenDeTrabajoArchivo.getLastError() << "\n";
    }
}

// ===================== CICLO DE VIDA DE LA ORDEN =====================

void OrdenesDeTrabajoManager::aprobarPresupuesto()
{
    cambiarEstado(EstadoOrden::Presupuestada, EstadoOrden::Aprobada, "APROBAR PRESUPUESTO");
}

void OrdenesDeTrabajoManager::rechazarPresupuesto()
{
    cambiarEstado(EstadoOrden::Presupuestada, EstadoOrden::PresupuestoRechazado, "RECHAZAR PRESUPUESTO");
}

void OrdenesDeTrabajoManager::iniciarCalibracion()
{
    cambiarEstado(EstadoOrden::Aprobada, EstadoOrden::EnCalibracion, "INICIAR CALIBRACION");
}

void OrdenesDeTrabajoManager::finalizarOrden()
{
    int numero;
    std::cout << "\n--- FINALIZAR ORDEN (CARGAR RESULTADO) ---\n";
    std::cout << "Ingrese numero de orden: ";
    std::cin >> numero;

    int pos = _ordenDeTrabajoArchivo.buscarByID(numero);
    if (pos == -1)
    {
        std::cout << "No se encontro la orden ingresada.\n";
        return;
    }

    OrdenDeTrabajo reg = _ordenDeTrabajoArchivo.leer(pos);
    if (!reg.getActivo())
    {
        std::cout << "La orden esta dada de baja.\n";
        return;
    }

    if (reg.getEstado() != EstadoOrden::EnCalibracion)
    {
        std::cout << "Operacion no permitida. La orden esta " << estadoToString(reg.getEstado())
                  << " y debe estar En calibracion.\n";
        return;
    }

    int opcionResultado;
    do
    {
        std::cout << "Resultado de la calibracion (1 - Apto | 0 - No apto): ";
        std::cin >> opcionResultado;
    } while (opcionResultado != 0 && opcionResultado != 1);

    // La fecha de cierre no puede ser anterior a la de ingreso
    Fecha fechaCierre = Fecha::pedirFecha("Fecha de cierre");
    while (fechaCierre.toInt() < reg.getFechaIngreso().toInt())
    {
        std::cout << "La fecha de cierre no puede ser anterior a la de ingreso ("
                  << reg.getFechaIngreso().toString() << ").\n";
        fechaCierre = Fecha::pedirFecha("Fecha de cierre");
    }

    reg.setResultado(opcionResultado == 1);
    reg.setFechaCierre(fechaCierre);
    reg.setEstado(EstadoOrden::Finalizada);

    if (_ordenDeTrabajoArchivo.actualizar(pos, reg) == ArchivoError::Ok)
    {
        std::cout << "Orden finalizada con exito. Resultado: " << (reg.getResultado() ? "Apto" : "No apto") << "\n";
    }
    else
    {
        std::cout << "Error: " << _ordenDeTrabajoArchivo.getLastError() << "\n";
    }
}

// ===================== LISTADOS =====================

void OrdenesDeTrabajoManager::listarPorCliente()
{
    int idCliente;
    std::cout << "\n--- ORDENES POR CLIENTE ---\n";
    std::cout << "Ingrese ID del cliente: ";
    std::cin >> idCliente;

    int cant = _ordenDeTrabajoArchivo.getCantidadRegistros();
    int encontradas = 0;

    for (int i = 0; i < cant; i++)
    {
        OrdenDeTrabajo reg = _ordenDeTrabajoArchivo.leer(i);
        if (reg.getActivo() && reg.getIDCliente() == idCliente)
        {
            mostrarOrden(reg);
            encontradas++;
        }
    }

    std::cout << "Total de ordenes del cliente: " << encontradas << "\n";
}

void OrdenesDeTrabajoManager::listarPorEstado()
{
    int opcion;
    std::cout << "\n--- ORDENES POR ESTADO ---\n";
    std::cout << "0 - Presupuestada\n";
    std::cout << "1 - Aprobada\n";
    std::cout << "2 - Presupuesto rechazado\n";
    std::cout << "3 - En calibracion\n";
    std::cout << "4 - Finalizada\n";
    std::cout << "5 - Facturada\n";

    do
    {
        std::cout << "Ingrese el estado: ";
        std::cin >> opcion;
    } while (opcion < 0 || opcion > 5);

    EstadoOrden estadoBuscado = (EstadoOrden)opcion;

    int cant = _ordenDeTrabajoArchivo.getCantidadRegistros();
    int encontradas = 0;

    for (int i = 0; i < cant; i++)
    {
        OrdenDeTrabajo reg = _ordenDeTrabajoArchivo.leer(i);
        if (reg.getActivo() && reg.getEstado() == estadoBuscado)
        {
            mostrarOrden(reg);
            encontradas++;
        }
    }

    std::cout << "Total de ordenes en estado " << estadoToString(estadoBuscado) << ": " << encontradas << "\n";
}

void OrdenesDeTrabajoManager::listarPorTecnico()
{
    int legajo;
    std::cout << "\n--- ORDENES POR TECNICO ---\n";
    std::cout << "Ingrese legajo del tecnico: ";
    std::cin >> legajo;

    int cant = _ordenDeTrabajoArchivo.getCantidadRegistros();
    int encontradas = 0;

    for (int i = 0; i < cant; i++)
    {
        OrdenDeTrabajo reg = _ordenDeTrabajoArchivo.leer(i);
        if (reg.getActivo() && reg.getLegajoTecnico() == legajo)
        {
            mostrarOrden(reg);
            encontradas++;
        }
    }

    std::cout << "Total de ordenes del tecnico: " << encontradas << "\n";
}

void OrdenesDeTrabajoManager::listarPorRangoFechas()
{
    std::cout << "\n--- ORDENES POR RANGO DE FECHAS (FECHA DE INGRESO) ---\n";
    Fecha desde = Fecha::pedirFecha("Fecha desde");
    Fecha hasta = Fecha::pedirFecha("Fecha hasta");

    if (desde.toInt() > hasta.toInt())
    {
        std::cout << "La fecha desde no puede ser posterior a la fecha hasta.\n";
        return;
    }

    int cant = _ordenDeTrabajoArchivo.getCantidadRegistros();
    int encontradas = 0;

    for (int i = 0; i < cant; i++)
    {
        OrdenDeTrabajo reg = _ordenDeTrabajoArchivo.leer(i);
        int fechaIngreso = reg.getFechaIngreso().toInt();

        if (reg.getActivo() && fechaIngreso >= desde.toInt() && fechaIngreso <= hasta.toInt())
        {
            mostrarOrden(reg);
            encontradas++;
        }
    }

    std::cout << "Total de ordenes en el periodo: " << encontradas << "\n";
}
