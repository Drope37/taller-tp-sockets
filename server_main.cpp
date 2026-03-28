#include <iostream>
#include <string>
#include <arpa/inet.h>
#include "common_socket.h"
#include "common_protocol.h"
#include "server_tienda.h"

int main(int argc, char* argv[]) {
    if (argc != 4) {
        std::cerr << "Uso: ./server <puerto> <archivo_tienda> <binario/texto>\n";
        return 1;
    }

    try {
        std::string puerto = argv[1];
        std::string ruta_csv = argv[2];
        std::string modo_str = argv[3];
        bool es_binario = (modo_str == "binario");

        Tienda tienda(ruta_csv);

        Socket aceptador(puerto.c_str());
        Socket peer = aceptador.accept();

        Protocolo protocolo(peer);

        uint8_t op_login;
        peer.recvall(&op_login, 1);
        uint16_t len_be;
        peer.recvall(&len_be, 2);
        uint16_t len = ntohs(len_be);

        std::vector<char> user_buf(len + 1, 0);
        peer.recvall(user_buf.data(), len);
        std::string username(user_buf.data());

        std::cout << "Jugador conectado: " << username << "\n";

        uint8_t resp = es_binario ? MODE_BINARIO : MODE_TEXTO;
        peer.sendall(&resp, 1);

        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Error en servidor: " << e.what() << "\n";
        return 1;
    }
}