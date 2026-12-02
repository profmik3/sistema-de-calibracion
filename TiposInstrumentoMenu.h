
#pragma once
#include "Menu.h"
#include "TiposInstrumentoManager.h"

class TiposInstrumentoMenu : public Menu
{
    public:
        TiposInstrumentoMenu();
        void run();

    protected:

    private:
        TiposInstrumentoManager _tipoInstrumentoManager;
};
