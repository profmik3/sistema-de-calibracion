#include "InformesManager.h"
#include "Empleadoarchivo.h"
#include <iostream>
#include <iomanip>
#include <cstdio>

InformesManager::InformesManager()
{
}

// ===================== METODOS AUXILIARES =====================

bool InformesManager::estaEnRango(Fecha fecha, Fecha desde, Fecha hasta)
{
    return fecha.toInt() >= desde.toInt() && fecha.toInt() <= hasta.toInt();
}

// Una orden esta calibrada si termino la calibracion (Finalizada o ya Facturada)
bool InformesManager::estaCalibrada(OrdenDeTrabajo orden)
{
    return orden.getEstado() == EstadoOrden::Finalizada || orden.getEstado() == EstadoOrden::Facturada;
}

// Cantidad de meses que abarca el rango. Ej: 01/01/2026 al 30/04/2026 = 4 meses
int InformesManager::cantidadDeMeses(Fecha desde, Fecha hasta)
{
    return (hasta.getAnio() - desde.getAnio()) * 12 + (hasta.getMes() - desde.getMes()) + 1;
}

// Posicion del mes de una fecha dentro del rango (0 = primer mes del rango)
int InformesManager::indiceDeMes(Fecha fecha, Fecha desde)
{
    return (fecha.getAnio() - desde.getAnio()) * 12 + (fecha.getMes() - desde.getMes());
}

// Nombre del mes que ocupa la posicion "indice" del rango.
// Si el rango abarca mas de un anio, se agrega el anio para no confundir meses.
std::string InformesManager::nombreMes(int indice, Fecha desde, Fecha hasta)
{
    std::string meses[12] = {"ENERO", "FEBRERO", "MARZO", "ABRIL", "MAYO", "JUNIO",
                             "JULIO", "AGOSTO", "SEPTIEMBRE", "OCTUBRE", "NOVIEMBRE", "DICIEMBRE"};

    int mesAbsoluto = (desde.getMes() - 1) + indice;
    int mes = mesAbsoluto % 12;
    int anio = desde.getAnio() + mesAbsoluto / 12;

    std::string nombre = meses[mes];
    if (desde.getAnio() != hasta.getAnio())
    {
        char textoAnio[10];
        snprintf(textoAnio, 10, " %d", anio);
        nombre += textoAnio;
    }

    return nombre;
}

// 85.714 -> "85.7%"
std::string InformesManager::formatearPorcentaje(float porcentaje)
{
    char texto[20];
    snprintf(texto, 20, "%.1f%%", porcentaje);
    return texto;
}

// 1125000 -> "1.125.000"
std::string InformesManager::formatearImporte(float importe)
{
    char digitos[20];
    snprintf(digitos, 20, "%ld", (long)(importe + 0.5f));

    std::string numero = digitos;
    std::string resultado = "";
    int contador = 0;

    for (int i = numero.length() - 1; i >= 0; i--)
    {
        resultado = numero[i] + resultado;
        contador++;
        if (contador % 3 == 0 && i > 0)
        {
            resultado = "." + resultado;
        }
    }

    return resultado;
}

// ===================== INFORME 1: CANTIDAD DE INSTRUMENTOS CALIBRADOS =====================
// Calibraciones terminadas en el periodo (por fecha de cierre), agrupadas por mes.

void InformesManager::instrumentosCalibrados(Fecha desde, Fecha hasta)
{
    int cantMeses = cantidadDeMeses(desde, hasta);
    int* calibracionesPorMes = new int[cantMeses];
    for (int i = 0; i < cantMeses; i++)
    {
        calibracionesPorMes[i] = 0;
    }

    int cant = _ordenArchivo.getCantidadRegistros();
    int total = 0;

    for (int i = 0; i < cant; i++)
    {
        OrdenDeTrabajo orden = _ordenArchivo.leer(i);
        if (orden.getActivo() && estaCalibrada(orden) && estaEnRango(orden.getFechaCierre(), desde, hasta))
        {
            calibracionesPorMes[indiceDeMes(orden.getFechaCierre(), desde)]++;
            total++;
        }
    }

    std::cout << "\nVOLUMEN DE CALIBRACIONES (" << desde.toString() << " AL " << hasta.toString() << ")\n";
    std::cout << std::left << std::setw(18) << "MES" << "CANTIDAD DE INSTRUMENTOS\n";
    std::cout << std::left << std::setw(18) << "==========" << "========================\n";

    for (int i = 0; i < cantMeses; i++)
    {
        std::cout << std::left << std::setw(18) << nombreMes(i, desde, hasta) << calibracionesPorMes[i] << "\n";
    }

    std::cout << "------------------------------------------\n";
    std::cout << std::left << std::setw(18) << "TOTAL:" << total << "\n";

    delete[] calibracionesPorMes;
}

// ===================== INFORME 2: TOTAL DE ORDENES POR TECNICO =====================
// Por cada tecnico activo: ordenes que cerro (calibro) dentro del periodo.

void InformesManager::ordenesPorTecnico(Fecha desde, Fecha hasta)
{
    EmpleadoArchivo archivoEmpleados;
    int cantEmpleados = archivoEmpleados.getCantidadRegistros();

    if (cantEmpleados == 0)
    {
        std::cout << "No hay empleados registrados.\n";
        return;
    }

    // ordenesPorLegajo[legajo - 1] = ordenes cerradas por ese tecnico
    int* ordenesPorLegajo = new int[cantEmpleados];
    for (int i = 0; i < cantEmpleados; i++)
    {
        ordenesPorLegajo[i] = 0;
    }

    int cant = _ordenArchivo.getCantidadRegistros();
    for (int i = 0; i < cant; i++)
    {
        OrdenDeTrabajo orden = _ordenArchivo.leer(i);
        int legajo = orden.getLegajoTecnico();

        if (orden.getActivo() && estaCalibrada(orden) && estaEnRango(orden.getFechaCierre(), desde, hasta)
            && legajo >= 1 && legajo <= cantEmpleados)
        {
            ordenesPorLegajo[legajo - 1]++;
        }
    }

    std::cout << "\nRENDIMIENTO DE TECNICOS (" << desde.toString() << " AL " << hasta.toString() << ")\n";
    std::cout << std::left << std::setw(10) << "LEGAJO" << std::setw(28) << "NOMBRE Y APELLIDO" << "ORDENES COMPLETADAS\n";
    std::cout << std::left << std::setw(10) << "======" << std::setw(28) << "=================" << "===================\n";

    int tecnicosMostrados = 0;
    for (int i = 0; i < cantEmpleados; i++)
    {
        Empleado empleado = archivoEmpleados.leer(i);
        if (empleado.getActivo() && empleado.getRol() == RolEmpleado::Tecnico)
        {
            int legajo = empleado.getLegajo();
            int completadas = 0;
            if (legajo >= 1 && legajo <= cantEmpleados)
            {
                completadas = ordenesPorLegajo[legajo - 1];
            }

            std::cout << std::left << std::setw(10) << legajo
                      << std::setw(28) << empleado.getNombre()
                      << completadas << "\n";
            tecnicosMostrados++;
        }
    }

    if (tecnicosMostrados == 0)
    {
        std::cout << "No hay tecnicos activos.\n";
    }

    delete[] ordenesPorLegajo;
}

// ===================== INFORME 3: ESTADISTICA DE RESULTADOS =====================
// Ordenes finalizadas en el periodo: cuantos equipos resultaron aptos y cuantos rechazados.

void InformesManager::resultadosCalibracion(Fecha desde, Fecha hasta)
{
    int cant = _ordenArchivo.getCantidadRegistros();
    int aprobados = 0;
    int rechazados = 0;

    for (int i = 0; i < cant; i++)
    {
        OrdenDeTrabajo orden = _ordenArchivo.leer(i);
        if (orden.getActivo() && estaCalibrada(orden) && estaEnRango(orden.getFechaCierre(), desde, hasta))
        {
            if (orden.getResultado())
            {
                aprobados++;
            }
            else
            {
                rechazados++;
            }
        }
    }

    int total = aprobados + rechazados;

    std::cout << "\nESTADISTICA DE CALIDAD (" << desde.toString() << " AL " << hasta.toString() << ")\n";

    if (total == 0)
    {
        std::cout << "No hay calibraciones finalizadas en el periodo.\n";
        return;
    }

    std::cout << std::left << std::setw(22) << "RESULTADO FINAL" << std::setw(14) << "CANTIDAD" << "PORCENTAJE\n";
    std::cout << std::left << std::setw(22) << "===============" << std::setw(14) << "========" << "==========\n";
    std::cout << std::left << std::setw(22) << "APROBADOS" << std::setw(14) << aprobados
              << formatearPorcentaje((float)aprobados / total * 100) << "\n";
    std::cout << std::left << std::setw(22) << "RECHAZADOS" << std::setw(14) << rechazados
              << formatearPorcentaje((float)rechazados / total * 100) << "\n";
    std::cout << "------------------------------------------------\n";
    std::cout << std::left << std::setw(22) << "TOTAL CALIBRADOS:" << std::setw(14) << total << "100%\n";
}

// ===================== INFORME 4: FACTURACION POR PERIODO =====================
// Facturas vigentes emitidas en el periodo, agrupadas por mes: cantidad e importe total.

void InformesManager::facturacionPorPeriodo(Fecha desde, Fecha hasta)
{
    int cantMeses = cantidadDeMeses(desde, hasta);
    int* facturasPorMes = new int[cantMeses];
    float* importePorMes = new float[cantMeses];
    for (int i = 0; i < cantMeses; i++)
    {
        facturasPorMes[i] = 0;
        importePorMes[i] = 0;
    }

    int cant = _facturaArchivo.getCantidadRegistros();
    int totalFacturas = 0;
    float totalImporte = 0;

    for (int i = 0; i < cant; i++)
    {
        Factura factura = _facturaArchivo.leer(i);
        if (factura.getActivo() && estaEnRango(factura.getFechaEmision(), desde, hasta))
        {
            int mes = indiceDeMes(factura.getFechaEmision(), desde);
            facturasPorMes[mes]++;
            importePorMes[mes] += factura.getImporte();
            totalFacturas++;
            totalImporte += factura.getImporte();
        }
    }

    std::cout << "\nFACTURACION (" << desde.toString() << " AL " << hasta.toString() << ")\n";
    std::cout << std::left << std::setw(18) << "MES" << std::setw(14) << "FACTURAS" << "IMPORTE TOTAL\n";
    std::cout << std::left << std::setw(18) << "==========" << std::setw(14) << "========" << "=============\n";

    for (int i = 0; i < cantMeses; i++)
    {
        std::cout << std::left << std::setw(18) << nombreMes(i, desde, hasta)
                  << std::setw(14) << facturasPorMes[i]
                  << "$ " << std::right << std::setw(11) << formatearImporte(importePorMes[i]) << "\n";
    }

    std::cout << "---------------------------------------------\n";
    std::cout << std::left << std::setw(18) << "TOTAL:"
              << std::setw(14) << totalFacturas
              << "$ " << std::right << std::setw(11) << formatearImporte(totalImporte) << "\n";
    std::cout << std::left;

    delete[] facturasPorMes;
    delete[] importePorMes;
}

// ===================== INFORME 5: PRESUPUESTOS ACEPTADOS VS RECHAZADOS =====================
// Presupuestos realizados en el periodo (por fecha de ingreso de la orden).
// Aceptado: cualquier estado posterior a la aprobacion del cliente.

void InformesManager::presupuestosAceptadosVsRechazados(Fecha desde, Fecha hasta)
{
    int cant = _ordenArchivo.getCantidadRegistros();
    int aceptados = 0;
    int rechazados = 0;
    int pendientes = 0;

    for (int i = 0; i < cant; i++)
    {
        OrdenDeTrabajo orden = _ordenArchivo.leer(i);
        if (orden.getActivo() && estaEnRango(orden.getFechaIngreso(), desde, hasta))
        {
            if (orden.getEstado() == EstadoOrden::Presupuestada)
            {
                pendientes++;
            }
            else if (orden.getEstado() == EstadoOrden::PresupuestoRechazado)
            {
                rechazados++;
            }
            else
            {
                aceptados++;
            }
        }
    }

    int total = aceptados + rechazados + pendientes;

    std::cout << "\nPRESUPUESTOS (" << desde.toString() << " AL " << hasta.toString() << ")\n";

    if (total == 0)
    {
        std::cout << "No hay presupuestos en el periodo.\n";
        return;
    }

    std::cout << std::left << std::setw(22) << "ESTADO" << std::setw(14) << "CANTIDAD" << "PORCENTAJE\n";
    std::cout << std::left << std::setw(22) << "===============" << std::setw(14) << "========" << "==========\n";
    std::cout << std::left << std::setw(22) << "ACEPTADOS" << std::setw(14) << aceptados
              << formatearPorcentaje((float)aceptados / total * 100) << "\n";
    std::cout << std::left << std::setw(22) << "RECHAZADOS" << std::setw(14) << rechazados
              << formatearPorcentaje((float)rechazados / total * 100) << "\n";
    std::cout << std::left << std::setw(22) << "PENDIENTES" << std::setw(14) << pendientes
              << formatearPorcentaje((float)pendientes / total * 100) << "\n";
    std::cout << "------------------------------------------------\n";
    std::cout << std::left << std::setw(22) << "TOTAL PRESUPUESTOS:" << std::setw(14) << total << "100%\n";
}
