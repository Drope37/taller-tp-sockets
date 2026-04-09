#include <iostream>

#include "server_src/server_servidor.h"

int main(int argc, char* argv[]) {
    if (argc != 4) {
        std::cerr << "Uso: ./server <puerto> <archivo_tienda> <binario/texto>\n";
        return 1;
    }

    try {
        Servidor servidor(argv[1], argv[2], argv[3]);
        servidor.run();
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Error en servidor: " << e.what() << "\n";
        return 1;
    }
}
