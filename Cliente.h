#pragma once
#include <string>
#include "Direccion.h"

class Cliente
{
    public:
        Cliente();
        Cliente(int idCliente, std::string nombre, std::string apellido, std::string razonSocial, std::string cuit, Direccion direccion, std::string telefono, std::string email, bool activo);

        int getIDCliente();
        std::string getNombre();
        std::string getApellido();
        std::string getRazonSocial();
        std::string getCuit();
        Direccion getDireccion();
        std::string getTelefono();
        std::string getEmail();
        bool getActivo();

        void setIDCliente(int idCliente);
        void setNombre(std::string nombre);
        void setApellido(std::string apellido);
        void setRazonSocial(std::string razonSocial);
        void setCuit(std::string cuit);
        void setDireccion(Direccion direccion);
        void setTelefono(std::string telefono);
        void setEmail(std::string email);
        void setActivo(bool activo);

    protected:

    private:
        int _idCliente;
        char _nombre[40];
        char _apellido[40];
        char _razonSocial[50];
        char _cuit[14];
        Direccion _direccion;
        char _telefono[15];
        char _email[40];
        bool _activo;
};
