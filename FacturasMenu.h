#pragma once
#include "Menu.h"
#include "FacturasManager.h"

class FacturasMenu : public Menu
{
    public:
        FacturasMenu();
        void run();

    protected:

    private:
        FacturasManager _facturaManager;
};
