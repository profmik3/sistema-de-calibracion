#include "FacturaArchivo.h"
#include <cstdio>

FacturaArchivo::FacturaArchivo(std::string fileName)
{
    _fileName = fileName;
    _errorMessage = "";
}

ArchivoError FacturaArchivo::guardar(Factura reg)
{
    FILE* pFile = fopen(_fileName.c_str(), "ab");
    if (pFile == nullptr)
    {
        _errorMessage = "No se pudo abrir el archivo para escribir.";
        return ArchivoError::Abrir;
    }

    size_t escrito = fwrite(&reg, sizeof(Factura), 1, pFile);
    fclose(pFile);

    if (escrito == 1) return ArchivoError::Ok;

    _errorMessage = "Error al escribir el registro.";
    return ArchivoError::Escribir;
}

Factura FacturaArchivo::leer(int index)
{
    Factura reg;
    FILE* pFile = fopen(_fileName.c_str(), "rb");
    if (pFile == nullptr)
    {
        _errorMessage = "No se pudo abrir el archivo para leer.";
        return reg;
    }

    fseek(pFile, index * sizeof(Factura), SEEK_SET);
    fread(&reg, sizeof(Factura), 1, pFile);
    fclose(pFile);

    return reg;
}

ArchivoError FacturaArchivo::leerTodos(Factura reg[], int cant)
{
    FILE* pFile = fopen(_fileName.c_str(), "rb");
    if (pFile == nullptr)
    {
        _errorMessage = "No se pudo abrir el archivo para leer.";
        return ArchivoError::Abrir;
    }

    size_t leidos = fread(reg, sizeof(Factura), cant, pFile);
    fclose(pFile);

    if (leidos == (size_t)cant) return ArchivoError::Ok;

    _errorMessage = "Error al leer todos los registros.";
    return ArchivoError::Leer;
}

ArchivoError FacturaArchivo::actualizar(int index, Factura reg)
{
    FILE* pFile = fopen(_fileName.c_str(), "rb+");
    if (pFile == nullptr)
    {
        _errorMessage = "No se pudo abrir el archivo para actualizar.";
        return ArchivoError::Abrir;
    }

    fseek(pFile, index * sizeof(Factura), SEEK_SET);
    size_t escrito = fwrite(&reg, sizeof(Factura), 1, pFile);
    fclose(pFile);

    if (escrito == 1) return ArchivoError::Ok;

    _errorMessage = "Error al actualizar el registro.";
    return ArchivoError::Escribir;
}

int FacturaArchivo::buscarByID(int id)
{
    int cant = getCantidadRegistros();
    for (int i = 0; i < cant; i++)
    {
        Factura reg = leer(i);
        if (reg.getIDFactura() == id)
        {
            return i;
        }
    }
    return -1;
}

int FacturaArchivo::getCantidadRegistros()
{
    FILE* pFile = fopen(_fileName.c_str(), "rb");
    if (pFile == nullptr) return 0;

    fseek(pFile, 0, SEEK_END);
    long bytes = ftell(pFile);
    fclose(pFile);

    return bytes / sizeof(Factura);
}

int FacturaArchivo::getNewID()
{
    return getCantidadRegistros() + 1;
}

std::string FacturaArchivo::getLastError() { return _errorMessage; }
void FacturaArchivo::setFileName(std::string fileName) { _fileName = fileName; }
