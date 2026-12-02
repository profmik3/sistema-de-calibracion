#pragma once
#include "Menu.h"
#include "InformesManager.h"
#include "Fecha.h"

class InformesMenu : public Menu
{
    public:
        InformesMenu();
        void run();

    protected:

    private:
        InformesManager _informesManager;

        bool pedirRango(Fecha &desde, Fecha &hasta);
};
