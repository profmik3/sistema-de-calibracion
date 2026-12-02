#include "InstrumentoArchivo.h"
#include <cstdio>

InstrumentoArchivo::InstrumentoArchivo(std::string fileName)
{
    _fileName = fileName;
    _errorMessage = "";
}

ArchivoError InstrumentoArchivo::guardar(Instrumento reg)
{
    FILE* pFile = fopen(_fileName.c_str(), "ab");
    if (pFile == nullptr)
    {
        _errorMessage = "No se pudo abrir el archivo para escribir.";
        return ArchivoError::Abrir;
    }

    size_t escrito = fwrite(&reg, sizeof(Instrumento), 1, pFile);
    fclose(pFile);

    if (escrito == 1) return ArchivoError::Ok;

    _errorMessage = "Error al escribir el registro.";
    return ArchivoError::Escribir;
}

Instrumento InstrumentoArchivo::leer(int index)
{
    Instrumento reg;
    FILE* pFile = fopen(_fileName.c_str(), "rb");
    if (pFile == nullptr)
    {
        _errorMessage = "No se pudo abrir el archivo para leer.";
        return reg;
    }

    fseek(pFile, index * sizeof(Instrumento), SEEK_SET);
    fread(&reg, sizeof(Instrumento), 1, pFile);
    fclose(pFile);

    return reg;
}

ArchivoError InstrumentoArchivo::leerTodos(Instrumento reg[], int cant)
{
    FILE* pFile = fopen(_fileName.c_str(), "rb");
    if (pFile == nullptr)
    {
        _errorMessage = "No se pudo abrir el archivo para leer.";
        return ArchivoError::Abrir;
    }

    size_t leidos = fread(reg, sizeof(Instrumento), cant, pFile);
    fclose(pFile);

    if (leidos == (size_t)cant) return ArchivoError::Ok;

    _errorMessage = "Error al leer todos los registros.";
    return ArchivoError::Leer;
}

ArchivoError InstrumentoArchivo::actualizar(int index, Instrumento reg)
{
    FILE* pFile = fopen(_fileName.c_str(), "rb+");
    if (pFile == nullptr)
    {
        _errorMessage = "No se pudo abrir el archivo para actualizar.";
        return ArchivoError::Abrir;
    }

    fseek(pFile, index * sizeof(Instrumento), SEEK_SET);
    size_t escrito = fwrite(&reg, sizeof(Instrumento), 1, pFile);
    fclose(pFile);

    if (escrito == 1) return ArchivoError::Ok;

    _errorMessage = "Error al actualizar el registro.";
    return ArchivoError::Escribir;
}

int InstrumentoArchivo::buscarByID(int id)
{
    int cant = getCantidadRegistros();
    for (int i = 0; i < cant; i++)
    {
        Instrumento reg = leer(i);
        if (reg.getIDInstrumento() == id)
        {
            return i;
        }
    }
    return -1;
}

int InstrumentoArchivo::getCantidadRegistros()
{
    FILE* pFile = fopen(_fileName.c_str(), "rb");
    if (pFile == nullptr) return 0;

    fseek(pFile, 0, SEEK_END);
    long bytes = ftell(pFile);
    fclose(pFile);

    return bytes / sizeof(Instrumento);
}

int InstrumentoArchivo::getNewID()
{
    return getCantidadRegistros() + 1;
}

std::string InstrumentoArchivo::getLastError() { return _errorMessage; }
void InstrumentoArchivo::setFileName(std::string fileName) { _fileName = fileName; }
