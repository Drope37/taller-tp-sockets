#include "common_protocol.h"
#include <arpa/inet.h>
#include <string>
#include <vector>
#include <algorithm>
#include <map>
#include <iostream>

Protocolo::Protocolo(Socket& skt, uint8_t modo) : skt(skt), modo(modo) {}

void Protocolo::enviar_login(const std::string& username) {
    uint8_t op = OP_LOGIN;
    skt.sendall(&op, 1);

    uint16_t len = htons((uint16_t)username.size());
    skt.sendall(&len, 2);

    skt.sendall(username.c_str(), username.size());
}

std::string Protocolo::recibir_login() {
    uint8_t op;
    skt.recvall(&op, 1);

    uint16_t len_be;
    skt.recvall(&len_be, 2);
    uint16_t len = ntohs(len_be);

    std::vector<char> buffer(len);
    skt.recvall(buffer.data(), len);

    return std::string(buffer.begin(), buffer.end());
}

void Protocolo::set_modo(uint8_t modo) {
    this->modo = modo;
}

void Protocolo::enviar_modo(bool es_binario) {
    uint8_t modo = es_binario ? MODE_BINARIO : MODE_TEXTO;
    skt.sendall(&modo, 1);
}

uint8_t Protocolo::recibir_modo() {
    uint8_t modo;
    skt.recvall(&modo, 1);
    return modo;
}

uint8_t Protocolo::recibir_comando(std::string& argumento) {
    if (this->modo == MODE_BINARIO) {
        // TODO

        return 0xFF;
    } else {
        std::string linea;
        char c;
        int r = skt.recvall(&c, 1);
        if (r <= 0) return 0x00;
        while (true) {
            int r = skt.recvall(&c, 1);
            if (r == 0) return 0x00;
            if (c == '\n') break;
            linea += c;
        }
        size_t pos = linea.find(':');
        if (pos == std::string::npos) {
            if (linea == "tienda.contenido") {
                argumento = "";
                return OP_TIENDA;
            } else if (linea == "inventario.contenido") {
                argumento = "";
                return OP_INVENTARIO;
            }
        } else {
            std::string cmd = linea.substr(0, pos);
            argumento = linea.substr(pos + 1);

            if (cmd == "tienda.comprar") {
                return OP_COMPRAR;
            } else if (cmd == "tienda.vender") {
                return OP_VENDER;
            }
        }
    }
    return 0xFF; // comando desconocido
}

void Protocolo::enviar_pedido_tienda() {
    if (this->modo == MODE_BINARIO) {
        uint8_t op = OP_TIENDA;
        skt.sendall(&op, 1);
    } else {
        std::string msg = "tienda.contenido\n";
        skt.sendall(msg.c_str(), msg.size());
    }
}

void Protocolo::enviar_pedido_inventario() {
    if (this->modo == MODE_BINARIO) {
        uint8_t op = OP_INVENTARIO;
        skt.sendall(&op, 1);
    } else {
        std::string msg = "inventario.contenido\n";
        skt.sendall(msg.c_str(), msg.size());
    }
}

void Protocolo::enviar_tienda(const std::map<uint8_t, Item>& catalogo) {
    std::vector<Item> items;
    for (auto& par : catalogo) {
        items.push_back(par.second);
    }
    std::sort(items.begin(), items.end(), [](const Item& a, const Item& b) {
        return a.nombre < b.nombre;
    });

    for (auto& item : items) {
        std::string linea = item.nombre + "(" + std::to_string(item.stock) + ")," +
                            std::to_string(item.precio_compra) + "," +
                            std::to_string(item.precio_venta) + "\n";
        skt.sendall(linea.c_str(), linea.size());
    }

    skt.sendall("\n", 1);
}

void Protocolo::recibir_tienda() {
    std::string linea;
    char c;
    bool primera = true;

    while (true) {
        linea = "";
        while (true) {
            skt.recvall(&c, 1);
            if (c == '\n') break;
            linea += c;
        }

        if (linea.empty()) break;

        if (primera) {
            std::cout << "Tienda:\n";
            primera = false;
        }

        size_t pos_paren = linea.find('(');
        size_t pos_cierre = linea.find(')');
        std::string nombre = linea.substr(0, pos_paren);
        std::string stock = linea.substr(pos_paren + 1, pos_cierre - pos_paren - 1);
        std::string resto = linea.substr(pos_cierre + 2);
        size_t pos_coma = resto.find(',');
        std::string compra = resto.substr(0, pos_coma);
        std::string venta = resto.substr(pos_coma + 1);

        std::cout << "    - " << nombre << " (" << stock << ")"
                  << " - Compra: " << compra
                  << " - Venta: " << venta << "\n";
    }
}

void Protocolo::enviar_inventario(uint16_t oro, const std::map<uint8_t, Item>& catalogo,
                                    const std::map<uint8_t, uint16_t>& inventario) {
    std::string primera = "oro:" + std::to_string(oro) + "\n";
    skt.sendall(primera.c_str(), primera.size());

    std::vector<Item> items;
    for (auto& par : inventario) {
        if (par.second > 0 && catalogo.count(par.first)) {
            items.push_back(catalogo.at(par.first));
        }
    }
    std::sort(items.begin(), items.end(), [](const Item& a, const Item& b) {
        return a.nombre < b.nombre;
    });

    for (auto& item : items) {
        std::string linea = item.nombre + "(" +
                            std::to_string(inventario.at(item.id)) + ")\n";
        skt.sendall(linea.c_str(), linea.size());
    }
    skt.sendall("\n", 1);
}

void Protocolo::recibir_inventario() {
    std::string linea;
    char c;
    bool primera = true;

    while (true) {
        linea = "";
        while (true) {
            skt.recvall(&c, 1);
            if (c == '\n') break;
            linea += c;
        }

        if (linea.empty()) break;

        if (primera) {
            std::cout << "Inventario:\n";
            primera = false;
        }

        if (linea.substr(0, 4) == "oro:") {
            std::cout << "    - Oro: " << linea.substr(4) << "\n";
        } else {
            size_t pos_paren = linea.find('(');
            size_t pos_cierre = linea.find(')');
            std::string nombre = linea.substr(0, pos_paren);
            std::string stock = linea.substr(pos_paren + 1, pos_cierre - pos_paren - 1);

            std::cout << "    - " << nombre << " (" << stock << ")\n";
        }
    }
}

void Protocolo::enviar_comprar(const std::string& objeto) {
    if (this->modo == MODE_BINARIO) {
        // TODO
    } else {
        std::string msg = "tienda.comprar:" + objeto + "\n";
        skt.sendall(msg.c_str(), msg.size());
    }
}

void Protocolo::enviar_vender(const std::string& objeto) {
    if (this->modo == MODE_BINARIO) {
        // TODO
    } else {
        std::string msg = "tienda.vender:" + objeto + "\n";
        skt.sendall(msg.c_str(), msg.size());
    }
}