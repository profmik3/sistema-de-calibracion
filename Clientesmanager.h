
#pragma once
#include "ClienteArchivo.h"
#include "Cliente.h"

class ClientesManager
{
    public:
        ClientesManager();

        void registrarCliente();
        void listarClientes();
        void modificarCliente();
        void eliminarCliente();

    protected:
        Cliente crearCliente();

    private:
        ClienteArchivo _clienteArchivo;
};
