
#pragma once

enum class Magnitud
{
    Presion = 0,
    Temperatura = 1
};

enum class EstadoOrden
{
    Presupuestada = 0,
    Aprobada = 1,
    PresupuestoRechazado = 2,
    EnCalibracion = 3,
    Finalizada = 4,
    Facturada = 5
};

enum class RolEmpleado
{
    Tecnico = 0,
    Administrativo = 1
};

enum class ArchivoError
{
    Ok = 0,
    Leer,
    Abrir,
    Escribir
};
