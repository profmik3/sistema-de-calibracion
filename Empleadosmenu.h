
#pragma once
#include "Menu.h"
#include "Empleadosmanager.h"

class EmpleadosMenu : public Menu
{
    public:
        EmpleadosMenu();
        void run();

    protected:

    private:
        EmpleadosManager _empleadoManager;
};
