#include "Empleadoarchivo.h"
#include <cstdio>

EmpleadoArchivo::EmpleadoArchivo(std::string fileName)
{
    _fileName = fileName;
    _errorMessage = "";
}

ArchivoError EmpleadoArchivo::guardar(Empleado reg)
{
    FILE* pFile = fopen(_fileName.c_str(), "ab");
    if (pFile == nullptr)
    {
        _errorMessage = "No se pudo abrir el archivo para escribir.";
        return ArchivoError::Abrir;
    }

    size_t escrito = fwrite(&reg, sizeof(Empleado), 1, pFile);
    fclose(pFile);

    if (escrito == 1) return ArchivoError::Ok;

    _errorMessage = "Error al escribir el registro.";
    return ArchivoError::Escribir;
}

Empleado EmpleadoArchivo::leer(int index)
{
    Empleado reg;
    FILE* pFile = fopen(_fileName.c_str(), "rb");
    if (pFile == nullptr)
    {
        _errorMessage = "No se pudo abrir el archivo para leer.";
        return reg;
    }

    fseek(pFile, index * sizeof(Empleado), SEEK_SET);
    fread(&reg, sizeof(Empleado), 1, pFile);
    fclose(pFile);

    return reg;
}

ArchivoError EmpleadoArchivo::leerTodos(Empleado reg[], int cant)
{
    FILE* pFile = fopen(_fileName.c_str(), "rb");
    if (pFile == nullptr)
    {
        _errorMessage = "No se pudo abrir el archivo para leer.";
        return ArchivoError::Abrir;
    }

    size_t leidos = fread(reg, sizeof(Empleado), cant, pFile);
    fclose(pFile);

    if (leidos == (size_t)cant) return ArchivoError::Ok;

    _errorMessage = "Error al leer todos los registros.";
    return ArchivoError::Leer;
}

ArchivoError EmpleadoArchivo::actualizar(int index, Empleado reg)
{
    FILE* pFile = fopen(_fileName.c_str(), "rb+");
    if (pFile == nullptr)
    {
        _errorMessage = "No se pudo abrir el archivo para actualizar.";
        return ArchivoError::Abrir;
    }

    fseek(pFile, index * sizeof(Empleado), SEEK_SET);
    size_t escrito = fwrite(&reg, sizeof(Empleado), 1, pFile);
    fclose(pFile);

    if (escrito == 1) return ArchivoError::Ok;

    _errorMessage = "Error al actualizar el registro.";
    return ArchivoError::Escribir;
}

int EmpleadoArchivo::buscarByID(int legajo)
{
    int cant = getCantidadRegistros();
    for (int i = 0; i < cant; i++)
    {
        Empleado reg = leer(i);
        if (reg.getLegajo() == legajo)
        {
            return i;
        }
    }
    return -1;
}

int EmpleadoArchivo::getCantidadRegistros()
{
    FILE* pFile = fopen(_fileName.c_str(), "rb");
    if (pFile == nullptr) return 0;

    fseek(pFile, 0, SEEK_END);
    long bytes = ftell(pFile);
    fclose(pFile);

    return bytes / sizeof(Empleado);
}

int EmpleadoArchivo::getNewID()
{
    return getCantidadRegistros() + 1;
}

std::string EmpleadoArchivo::getLastError() { return _errorMessage; }
void EmpleadoArchivo::setFileName(std::string fileName) { _fileName = fileName; }
