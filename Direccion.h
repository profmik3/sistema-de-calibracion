
#pragma once
#include <string>

class Direccion
{
    public:
        Direccion();
        Direccion(std::string calle, int altura, std::string localidad);

        std::string getCalle();
        int getAltura();
        std::string getLocalidad();

        void setCalle(std::string calle);
        void setAltura(int altura);
        void setLocalidad(std::string localidad);

    protected:

    private:
        char _calle[40];
        int _altura;
        char _localidad[40];
};
