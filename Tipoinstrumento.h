
#pragma once
#include <string>

class TipoInstrumento
{
    public:
        TipoInstrumento();
        TipoInstrumento(int idTipo, std::string nombre, float precioBase, bool activo);

        int getIDTipo();
        std::string getNombre();
        float getPrecioBase();
        bool getActivo();

        void setIDTipo(int idTipo);
        void setNombre(std::string nombre);
        void setPrecioBase(float precioBase);
        void setActivo(bool activo);

    protected:

    private:
        int _idTipo;
        char _nombre[30];
        float _precioBase;
        bool _activo;
};
