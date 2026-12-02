#pragma once
#include "Menu.h"
#include "OrdenesDeTrabajoManager.h"

class OrdenesDeTrabajoMenu : public Menu
{
    public:
        OrdenesDeTrabajoMenu();
        void run();

    protected:

    private:
        OrdenesDeTrabajoManager _ordenDeTrabajoManager;
};
