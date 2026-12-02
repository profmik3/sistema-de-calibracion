#include "ClienteArchivo.h"
#include <cstdio>

ClienteArchivo::ClienteArchivo(std::string fileName)
{
    _fileName = fileName;
    _errorMessage = "";
}

ArchivoError ClienteArchivo::guardar(Cliente reg)
{
    FILE* pFile = fopen(_fileName.c_str(), "ab");
    if (pFile == nullptr)
    {
        _errorMessage = "No se pudo abrir el archivo para escribir.";
        return ArchivoError::Abrir;
    }

    size_t escrito = fwrite(&reg, sizeof(Cliente), 1, pFile);
    fclose(pFile);

    if (escrito == 1) return ArchivoError::Ok;

    _errorMessage = "Error al escribir el registro.";
    return ArchivoError::Escribir;
}

Cliente ClienteArchivo::leer(int index)
{
    Cliente reg;
    FILE* pFile = fopen(_fileName.c_str(), "rb");
    if (pFile == nullptr)
    {
        _errorMessage = "No se pudo abrir el archivo para leer.";
        return reg;
    }

    fseek(pFile, index * sizeof(Cliente), SEEK_SET);
    fread(&reg, sizeof(Cliente), 1, pFile);
    fclose(pFile);

    return reg;
}

ArchivoError ClienteArchivo::leerTodos(Cliente reg[], int cant)
{
    FILE* pFile = fopen(_fileName.c_str(), "rb");
    if (pFile == nullptr)
    {
        _errorMessage = "No se pudo abrir el archivo para leer.";
        return ArchivoError::Abrir;
    }

    size_t leidos = fread(reg, sizeof(Cliente), cant, pFile);
    fclose(pFile);

    if (leidos == (size_t)cant) return ArchivoError::Ok;

    _errorMessage = "Error al leer todos los registros.";
    return ArchivoError::Leer;
}

ArchivoError ClienteArchivo::actualizar(int index, Cliente reg)
{
    FILE* pFile = fopen(_fileName.c_str(), "rb+");
    if (pFile == nullptr)
    {
        _errorMessage = "No se pudo abrir el archivo para actualizar.";
        return ArchivoError::Abrir;
    }

    fseek(pFile, index * sizeof(Cliente), SEEK_SET);
    size_t escrito = fwrite(&reg, sizeof(Cliente), 1, pFile);
    fclose(pFile);

    if (escrito == 1) return ArchivoError::Ok;

    _errorMessage = "Error al actualizar el registro.";
    return ArchivoError::Escribir;
}

int ClienteArchivo::buscarByID(int id)
{
    int cant = getCantidadRegistros();
    for (int i = 0; i < cant; i++)
    {
        Cliente reg = leer(i);
        if (reg.getIDCliente() == id)
        {
            return i;
        }
    }
    return -1;
}

int ClienteArchivo::getCantidadRegistros()
{
    FILE* pFile = fopen(_fileName.c_str(), "rb");
    if (pFile == nullptr) return 0;

    fseek(pFile, 0, SEEK_END);
    long bytes = ftell(pFile);
    fclose(pFile);

    return bytes / sizeof(Cliente);
}

int ClienteArchivo::getNewID()
{
    return getCantidadRegistros() + 1;
}

std::string ClienteArchivo::getLastError() { return _errorMessage; }
void ClienteArchivo::setFileName(std::string fileName) { _fileName = fileName; }
