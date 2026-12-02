
#pragma once
#include "Menu.h"
#include "Clientesmanager.h"

class ClientesMenu : public Menu
{
    public:
        ClientesMenu();
        void run();

    protected:

    private:
        ClientesManager _clienteManager;
};
