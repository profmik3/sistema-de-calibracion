#pragma once
#include <string>

class Fecha
{
    public:
        Fecha();
        Fecha(int dia, int mes, int anio);

        int getDia();
        int getMes();
        int getAnio();

        void setDia(int dia);
        void setMes(int mes);
        void setAnio(int anio);

        std::string toString();
        bool esValida();
        int toInt();

        // Pide una fecha por teclado (DD/MM/AAAA) hasta que sea valida.
        // Es static porque no necesita un objeto Fecha previo: se llama Fecha::pedirFecha("...")
        static Fecha pedirFecha(std::string mensaje);

    protected:

    private:
        int _dia;
        int _mes;
        int _anio;
};
