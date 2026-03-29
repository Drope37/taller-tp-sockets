#include <iostream>
#include <string>
#include "common_socket.h"
#include "common_protocol.h"
#include "client_cliente.h"

int main(int argc, char* argv[]) {
    if (argc != 4) {
        std::cerr << "Uso: ./client <host> <puerto> <username>\n";
        return 1;
    }

    try {
        Cliente cliente(argv[1], argv[2], argv[3]);
        cliente.run();
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Error en cliente: " << e.what() << "\n";
        return 1;
    }
}