#pragma once
#include "Menu.h"
#include "InstrumentosManager.h"

class InstrumentosMenu : public Menu
{
    public:
        InstrumentosMenu();
        void run();

    protected:

    private:
        InstrumentosManager _instrumentoManager;
};
