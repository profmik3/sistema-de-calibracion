#include "Fecha.h"
#include <cstdio>
#include <iostream>
#include <limits>

Fecha::Fecha()
{
    _dia = 0;
    _mes = 0;
    _anio = 0;
}

Fecha::Fecha(int dia, int mes, int anio)
{
    setDia(dia);
    setMes(mes);
    setAnio(anio);
}

int Fecha::getDia() { return _dia; }
int Fecha::getMes() { return _mes; }
int Fecha::getAnio() { return _anio; }

void Fecha::setDia(int dia) { _dia = dia; }
void Fecha::setMes(int mes) { _mes = mes; }
void Fecha::setAnio(int anio) { _anio = anio; }

bool Fecha::esValida()
{
    if (_anio < 1900 || _mes < 1 || _mes > 12 || _dia < 1)
    {
        return false;
    }

    int diasPorMes[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    bool esBisiesto = (_anio % 4 == 0 && _anio % 100 != 0) || (_anio % 400 == 0);
    if (esBisiesto)
    {
        diasPorMes[1] = 29;
    }

    return _dia <= diasPorMes[_mes - 1];
}

// Devuelve la fecha como AAAAMMDD para poder compararla con < y >
int Fecha::toInt()
{
    return _anio * 10000 + _mes * 100 + _dia;
}

std::string Fecha::toString()
{
    if (_anio == 0)
    {
        return "-";
    }

    char texto[20];
    snprintf(texto, 20, "%02d/%02d/%04d", _dia, _mes, _anio);

    return texto;
}

Fecha Fecha::pedirFecha(std::string mensaje)
{
    int dia, mes, anio;
    char separador;
    Fecha fecha;
    bool valida = false;

    do
    {
        std::cout << mensaje << " (DD/MM/AAAA): ";
        std::cin >> dia >> separador >> mes >> separador >> anio;

        if (std::cin.fail())
        {
            // Si se ingresaron letras, se limpia el error para no quedar en un bucle infinito
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
        else
        {
            fecha = Fecha(dia, mes, anio);
            valida = fecha.esValida();
        }

        if (!valida)
        {
            std::cout << "Fecha invalida. Ingrese la fecha con el formato DD/MM/AAAA.\n";
        }
    } while (!valida);

    return fecha;
}
