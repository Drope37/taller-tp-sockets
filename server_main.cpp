#include <iostream>
#include <string>
#include <vector>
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
        uint8_t modo = es_binario ? MODE_BINARIO : MODE_TEXTO;

        Tienda tienda(ruta_csv);

        Socket aceptador(puerto.c_str());
        Socket peer = aceptador.accept();   

        Protocolo protocolo(peer, modo);

        std::string username = protocolo.recibir_login();
        std::cout << "Jugador conectado: " << username << "\n";

        protocolo.enviar_modo(es_binario);

        std::string argumento;
        bool running = true;
        while (running) {
            uint8_t op = protocolo.recibir_comando(argumento);
            switch (op) {
                case OP_TIENDA:
                    protocolo.enviar_tienda(tienda.obtener_catalogo());
                    break;
                case OP_INVENTARIO:
                    // responder con el inventario del jugador
                    break;
                case OP_COMPRAR:
                    // procesar la compra del jugador
                    break;
                case OP_VENDER:
                    // procesar la venta del jugador
                    break;
                default:
                    running = false;
                    break;
            }
        }

        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Error en servidor: " << e.what() << "\n";
        return 1;
    }
}