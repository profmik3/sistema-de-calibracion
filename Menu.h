#pragma once
#include <string>

class Menu
{
    public:
        Menu(int cantidadItems, std::string titulo = "");
        ~Menu();

        void setItem(int indice, std::string texto);
        void dibujarMenu();
        int obtenerRespuesta();
        void pausar();

    protected:

    private:
        std::string* _vOpciones;
        int _cantItems;
        std::string _titulo;
};
