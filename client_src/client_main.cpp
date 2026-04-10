#include <iostream>
#include <string>

#include "../common_src/constantes.h"

#include "client_cliente.h"

int main(int argc, char* argv[]) {
    if (argc != ARGS_CLIENTE) {
        std::cerr << "Uso: ./client <host> <puerto> <username>\n";
        return 1;
    }

    try {
        Cliente cliente(argv[ARG_CLIENTE_HOST], argv[ARG_CLIENTE_PUERTO],
                        argv[ARG_CLIENTE_USERNAME]);
        cliente.run();
        return 0;
    } catch (const std::exception& e) {
        std::cerr << MSG_ERROR_CLIENTE << e.what() << "\n";
        return 1;
    }
}
