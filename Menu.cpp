#include "Menu.h"
#include <iostream>
#include <limits>
#include <cstdlib>

Menu::Menu(int cantidadItems, std::string titulo)
{
    _cantItems = cantidadItems;
    _vOpciones = new std::string[_cantItems];
    _titulo = titulo;
}

Menu::~Menu()
{
    delete[] _vOpciones;
}

void Menu::setItem(int indice, std::string texto)
{
    if (indice >= 0 && indice < _cantItems)
    {
        _vOpciones[indice] = texto;
    }
}

void Menu::dibujarMenu()
{
    // Se limpia la consola para que cada menu arranque en una pantalla nueva
    system("cls");

    std::cout << "=======================================\n";
    if (_titulo != "")
    {
        std::cout << "  " << _titulo << "\n";
        std::cout << "=======================================\n";
    }
    for (int i = 0; i < _cantItems; i++)
    {
        std::cout << i + 1 << ". " << _vOpciones[i] << "\n";
    }
    std::cout << "0. Volver / Salir\n";
    std::cout << "=======================================\n";
}

int Menu::obtenerRespuesta()
{
    int opcion;
    std::cout << "Seleccione una opcion: ";
    std::cin >> opcion;

    // Si se ingresa una letra, se limpia el error y se devuelve una opcion invalida
    if (std::cin.fail())
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return -1;
    }

    return opcion;
}

// Espera una tecla antes de volver a dibujar el menu, asi se puede leer el resultado
void Menu::pausar()
{
    std::cout << "\n";
    system("pause");
}
