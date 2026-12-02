#pragma once
#include <string>
#include "Cliente.h"
#include "Enums.h"

class ClienteArchivo
{
    public:
        ClienteArchivo(std::string fileName = "clientes.dat");

        ArchivoError guardar(Cliente reg);
        Cliente leer(int index);
        ArchivoError leerTodos(Cliente reg[], int cant);
        ArchivoError actualizar(int index, Cliente reg);
        int buscarByID(int id);
        int getCantidadRegistros();
        int getNewID();
        std::string getLastError();
        void setFileName(std::string fileName);

    protected:

    private:
        std::string _fileName;
        std::string _errorMessage;
};
