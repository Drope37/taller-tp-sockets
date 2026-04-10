#include <iostream>

#include "../common_src/constantes.h"

#include "server_servidor.h"

int main(int argc, char* argv[]) {
    if (argc != ARGS_SERVIDOR) {
        std::cerr << "Uso: ./server <puerto> <archivo_tienda> <binario/texto>\n";
        return 1;
    }

    try {
        Servidor servidor(argv[ARG_SERVIDOR_PUERTO], argv[ARG_SERVIDOR_CSV],
                          argv[ARG_SERVIDOR_MODO]);
        servidor.run();
        return 0;
    } catch (const std::exception& e) {
        std::cerr << MSG_ERROR_SERVIDOR << e.what() << "\n";
        return 1;
    }
}
