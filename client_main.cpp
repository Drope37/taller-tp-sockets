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
        Protocolo protocolo(skt, 0);

        protocolo.enviar_login(username);

        uint8_t modo = protocolo.recibir_modo();
        protocolo.set_modo(modo);

        std::string linea;
        while (std::getline(std::cin, linea)) {
            if (linea == "salir") break;

            size_t pos = linea.find(' ');
            std::string comando, argumento;
            if (pos == std::string::npos) {
                comando = linea;
                argumento = "";
            } else {
                comando = linea.substr(0, pos);
                argumento = linea.substr(pos + 1);
            }

            if (comando == "tienda") {
                protocolo.enviar_pedido_tienda();
                protocolo.recibir_tienda();
            } else if (comando == "inventario") {
                protocolo.enviar_pedido_inventario();
                protocolo.recibir_inventario();
            } else if (comando == "comprar") {
                protocolo.enviar_comprar(argumento);
            } else if (comando == "vender") {
                protocolo.enviar_vender(argumento);
            }

        }

        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Error en cliente: " << e.what() << "\n";
        return 1;
    }
}