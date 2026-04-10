#include "client_cliente.h"

#include <functional>
#include <iostream>
#include <map>
#include <string>

#include "../common_src/constantes.h"

Cliente::Cliente(const std::string& host, const std::string& puerto, const std::string& username):
        protocolo(Socket(host.c_str(), puerto.c_str()), 0) {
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
        std::string comando = (pos == std::string::npos) ? linea : linea.substr(0, pos);
        std::string argumento = (pos == std::string::npos) ? "" : linea.substr(pos + 1);

        std::map<std::string, std::function<void()>> comandos = {
                {CMD_TIENDA,
                 [&]() {
                     protocolo.enviar_pedido_tienda();
                     protocolo.recibir_tienda();
                 }},
                {CMD_INVENTARIO,
                 [&]() {
                     protocolo.enviar_pedido_inventario();
                     protocolo.recibir_inventario();
                 }},
                {CMD_COMPRAR, [&]() { protocolo.enviar_comprar(argumento); }},
                {CMD_VENDER, [&]() { protocolo.enviar_vender(argumento); }}};

        auto it = comandos.find(comando);
        if (it != comandos.end())
            it->second();
    }
}
