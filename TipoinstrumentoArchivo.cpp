
#include "TipoinstrumentoArchivo.h"
#include <cstdio>

TipoInstrumentoArchivo::TipoInstrumentoArchivo(std::string fileName)
{
    _fileName = fileName;
    _errorMessage = "";
}

ArchivoError TipoInstrumentoArchivo::guardar(TipoInstrumento reg)
{
    FILE* pFile = fopen(_fileName.c_str(), "ab");
    if (pFile == nullptr)
    {
        _errorMessage = "No se pudo abrir el archivo para escribir.";
        return ArchivoError::Abrir;
    }

    size_t escrito = fwrite(&reg, sizeof(TipoInstrumento), 1, pFile);
    fclose(pFile);

    if (escrito == 1) return ArchivoError::Ok;

    _errorMessage = "Error al escribir el registro.";
    return ArchivoError::Escribir;
}

TipoInstrumento TipoInstrumentoArchivo::leer(int index)
{
    TipoInstrumento reg;
    FILE* pFile = fopen(_fileName.c_str(), "rb");
    if (pFile == nullptr)
    {
        _errorMessage = "No se pudo abrir el archivo para leer.";
        return reg;
    }

    fseek(pFile, index * sizeof(TipoInstrumento), SEEK_SET);
    fread(&reg, sizeof(TipoInstrumento), 1, pFile);
    fclose(pFile);

    return reg;
}

ArchivoError TipoInstrumentoArchivo::leerTodos(TipoInstrumento reg[], int cant)
{
    FILE* pFile = fopen(_fileName.c_str(), "rb");
    if (pFile == nullptr)
    {
        _errorMessage = "No se pudo abrir el archivo para leer.";
        return ArchivoError::Abrir;
    }

    size_t leidos = fread(reg, sizeof(TipoInstrumento), cant, pFile);
    fclose(pFile);

    if (leidos == (size_t)cant) return ArchivoError::Ok;

    _errorMessage = "Error al leer todos los registros.";
    return ArchivoError::Leer;
}

ArchivoError TipoInstrumentoArchivo::actualizar(int index, TipoInstrumento reg)
{
    FILE* pFile = fopen(_fileName.c_str(), "rb+");
    if (pFile == nullptr)
    {
        _errorMessage = "No se pudo abrir el archivo para actualizar.";
        return ArchivoError::Abrir;
    }

    fseek(pFile, index * sizeof(TipoInstrumento), SEEK_SET);
    size_t escrito = fwrite(&reg, sizeof(TipoInstrumento), 1, pFile);
    fclose(pFile);

    if (escrito == 1) return ArchivoError::Ok;

    _errorMessage = "Error al actualizar el registro.";
    return ArchivoError::Escribir;
}

int TipoInstrumentoArchivo::buscarByID(int id)
{
    int cant = getCantidadRegistros();
    for (int i = 0; i < cant; i++)
    {
        TipoInstrumento reg = leer(i);
        if (reg.getIDTipo() == id)
        {
            return i;
        }
    }
    return -1;
}

int TipoInstrumentoArchivo::getCantidadRegistros()
{
    FILE* pFile = fopen(_fileName.c_str(), "rb");
    if (pFile == nullptr) return 0;

    fseek(pFile, 0, SEEK_END);
    long bytes = ftell(pFile);
    fclose(pFile);

    return bytes / sizeof(TipoInstrumento);
}

int TipoInstrumentoArchivo::getNewID()
{
    return getCantidadRegistros() + 1;
}

std::string TipoInstrumentoArchivo::getLastError() { return _errorMessage; }
void TipoInstrumentoArchivo::setFileName(std::string fileName) { _fileName = fileName; }
