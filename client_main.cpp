#include <iostream>
#include <string>
#include "common_socket.h"
#include "common_protocol.h"

int main(int argc, char* argv[]) {
    if (argc != 4) {
        std::cerr << "Uso: ./client <host> <puerto> <username>\n";
        return 1;
    }

    try {
        std::string host = argv[1];
        std::string puerto = argv[2];
        std::string username = argv[3];

        Socket skt(host.c_str(), puerto.c_str());
        Protocolo protocolo(skt);

        protocolo.enviar_login(username);

        bool es_binario;
        protocolo.recibir_configuracion(es_binario);

        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Error en cliente: " << e.what() << "\n";
        return 1;
    }
}