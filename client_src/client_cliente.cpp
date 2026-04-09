#include "client_cliente.h"

#include <iostream>
#include <string>

#include "../common_src/constantes.h"

Cliente::Cliente(const std::string& host, const std::string& puerto, const std::string& username):
        skt(host.c_str(), puerto.c_str()), protocolo(skt, 0) {
    protocolo.enviar_login(username);
    uint8_t modo = protocolo.recibir_modo();
    protocolo.set_modo(modo);
}

void Cliente::run() {
    std::string linea;
    while (std::getline(std::cin, linea)) {
        if (linea == CMD_SALIR)
            break;

        size_t pos = linea.find(' ');
        std::string comando, argumento;
        if (pos == std::string::npos) {
            comando = linea;
            argumento = "";
        } else {
            comando = linea.substr(0, pos);
            argumento = linea.substr(pos + 1);
        }

        if (comando == CMD_TIENDA) {
            protocolo.enviar_pedido_tienda();
            protocolo.recibir_tienda();
        } else if (comando == CMD_INVENTARIO) {
            protocolo.enviar_pedido_inventario();
            protocolo.recibir_inventario();
        } else if (comando == CMD_COMPRAR) {
            protocolo.enviar_comprar(argumento);
        } else if (comando == CMD_VENDER) {
            protocolo.enviar_vender(argumento);
        }
    }
}
