#include "OrdenDeTrabajoArchivo.h"
#include <cstdio>

OrdenDeTrabajoArchivo::OrdenDeTrabajoArchivo(std::string fileName)
{
    _fileName = fileName;
    _errorMessage = "";
}

ArchivoError OrdenDeTrabajoArchivo::guardar(OrdenDeTrabajo reg)
{
    FILE* pFile = fopen(_fileName.c_str(), "ab");
    if (pFile == nullptr)
    {
        _errorMessage = "No se pudo abrir el archivo para escribir.";
        return ArchivoError::Abrir;
    }

    size_t escrito = fwrite(&reg, sizeof(OrdenDeTrabajo), 1, pFile);
    fclose(pFile);

    if (escrito == 1) return ArchivoError::Ok;

    _errorMessage = "Error al escribir el registro.";
    return ArchivoError::Escribir;
}

OrdenDeTrabajo OrdenDeTrabajoArchivo::leer(int index)
{
    OrdenDeTrabajo reg;
    FILE* pFile = fopen(_fileName.c_str(), "rb");
    if (pFile == nullptr)
    {
        _errorMessage = "No se pudo abrir el archivo para leer.";
        return reg;
    }

    fseek(pFile, index * sizeof(OrdenDeTrabajo), SEEK_SET);
    fread(&reg, sizeof(OrdenDeTrabajo), 1, pFile);
    fclose(pFile);

    return reg;
}

ArchivoError OrdenDeTrabajoArchivo::leerTodos(OrdenDeTrabajo reg[], int cant)
{
    FILE* pFile = fopen(_fileName.c_str(), "rb");
    if (pFile == nullptr)
    {
        _errorMessage = "No se pudo abrir el archivo para leer.";
        return ArchivoError::Abrir;
    }

    size_t leidos = fread(reg, sizeof(OrdenDeTrabajo), cant, pFile);
    fclose(pFile);

    if (leidos == (size_t)cant) return ArchivoError::Ok;

    _errorMessage = "Error al leer todos los registros.";
    return ArchivoError::Leer;
}

ArchivoError OrdenDeTrabajoArchivo::actualizar(int index, OrdenDeTrabajo reg)
{
    FILE* pFile = fopen(_fileName.c_str(), "rb+");
    if (pFile == nullptr)
    {
        _errorMessage = "No se pudo abrir el archivo para actualizar.";
        return ArchivoError::Abrir;
    }

    fseek(pFile, index * sizeof(OrdenDeTrabajo), SEEK_SET);
    size_t escrito = fwrite(&reg, sizeof(OrdenDeTrabajo), 1, pFile);
    fclose(pFile);

    if (escrito == 1) return ArchivoError::Ok;

    _errorMessage = "Error al actualizar el registro.";
    return ArchivoError::Escribir;
}

int OrdenDeTrabajoArchivo::buscarByID(int id)
{
    int cant = getCantidadRegistros();
    for (int i = 0; i < cant; i++)
    {
        OrdenDeTrabajo reg = leer(i);
        if (reg.getNumeroOrden() == id)
        {
            return i;
        }
    }
    return -1;
}

int OrdenDeTrabajoArchivo::getCantidadRegistros()
{
    FILE* pFile = fopen(_fileName.c_str(), "rb");
    if (pFile == nullptr) return 0;

    fseek(pFile, 0, SEEK_END);
    long bytes = ftell(pFile);
    fclose(pFile);

    return bytes / sizeof(OrdenDeTrabajo);
}

int OrdenDeTrabajoArchivo::getNewID()
{
    return getCantidadRegistros() + 1;
}

std::string OrdenDeTrabajoArchivo::getLastError() { return _errorMessage; }
void OrdenDeTrabajoArchivo::setFileName(std::string fileName) { _fileName = fileName; }
