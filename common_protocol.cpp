#include "common_protocol.h"

#include <algorithm>
#include <iostream>
#include <map>
#include <string>
#include <vector>

#include <arpa/inet.h>

#include "common_utils.h"

Protocolo::Protocolo(Socket& skt, uint8_t modo): skt(skt), modo(modo) {}

uint8_t Protocolo::nombre_a_id(const std::string& nombre) {
    if (nombre == "espada")
        return ID_ESPADA;
    if (nombre == "arco compuesto")
        return ID_ARCO_COMPUESTO;
    if (nombre == "flauta elfica")
        return ID_FLAUTA_ELFICA;
    if (nombre == "vara de fresno")
        return ID_VARA_FRESNO;
    if (nombre == "armadura de hierro")
        return ID_ARMADURA_HIERRO;
    return 0xFF;
}

std::string Protocolo::id_a_nombre(uint8_t id) {
    if (id == ID_ESPADA)
        return "Espada";
    if (id == ID_ARCO_COMPUESTO)
        return "Arco compuesto";
    if (id == ID_FLAUTA_ELFICA)
        return "Flauta elfica";
    if (id == ID_VARA_FRESNO)
        return "Vara de fresno";
    if (id == ID_ARMADURA_HIERRO)
        return "Armadura de hierro";
    return "";
}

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

void Protocolo::set_modo(uint8_t modo) { this->modo = modo; }

void Protocolo::enviar_modo(bool es_binario) {
    uint8_t modo_a_enviar = es_binario ? MODE_BINARIO : MODE_TEXTO;
    skt.sendall(&modo_a_enviar, 1);
}

uint8_t Protocolo::recibir_modo() {
    uint8_t modo_recibido;
    skt.recvall(&modo_recibido, 1);
    return modo_recibido;
}

uint8_t Protocolo::recibir_comando(std::string& argumento) {
    if (this->modo == MODE_BINARIO) {
        uint8_t op;
        int r = skt.recvall(&op, 1);
        if (r == 0)
            return OP_SALIR;

        if (op == OP_COMPRAR || op == OP_VENDER) {
            uint8_t id;
            skt.recvall(&id, 1);
            argumento = id_a_nombre(id);
        } else {
            argumento = "";
        }

        return op;
    } else {
        std::string linea;
        char c;
        while (true) {
            int r = skt.recvall(&c, 1);
            if (r == 0)
                return OP_SALIR;
            if (c == '\n')
                break;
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
    return 0xFF;  // comando desconocido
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
    std::transform(catalogo.begin(), catalogo.end(), std::back_inserter(items),
                   [](const auto& par) { return par.second; });
    std::sort(items.begin(), items.end(),
              [](const Item& a, const Item& b) { return a.nombre < b.nombre; });

    if (this->modo == MODE_BINARIO) {
        uint8_t op = OP_TIENDA;
        skt.sendall(&op, 1);

        uint16_t cant = htons((uint16_t)items.size());
        skt.sendall(&cant, 2);

        for (const auto& item: items) {
            skt.sendall(&item.id, 1);
            uint16_t stock = htons(item.stock);
            uint16_t compra = htons(item.precio_compra);
            uint16_t venta = htons(item.precio_venta);
            skt.sendall(&stock, 2);
            skt.sendall(&compra, 2);
            skt.sendall(&venta, 2);
        }
    } else {
        for (const auto& item: items) {
            std::string linea = item.nombre + "(" + std::to_string(item.stock) + ")," +
                                std::to_string(item.precio_compra) + "," +
                                std::to_string(item.precio_venta) + "\n";
            skt.sendall(linea.c_str(), linea.size());
        }
        skt.sendall("\n", 1);
    }
}

void Protocolo::recibir_tienda() {
    if (this->modo == MODE_BINARIO) {
        uint8_t op;
        skt.recvall(&op, 1);

        uint16_t cant_be;
        skt.recvall(&cant_be, 2);
        uint16_t cant = ntohs(cant_be);

        std::cout << "Tienda:\n";
        for (uint16_t i = 0; i < cant; i++) {
            uint8_t id;
            uint16_t stock_be, compra_be, venta_be;
            skt.recvall(&id, 1);
            skt.recvall(&stock_be, 2);
            skt.recvall(&compra_be, 2);
            skt.recvall(&venta_be, 2);

            std::string nombre = id_a_nombre(id);
            uint16_t stock = ntohs(stock_be);
            uint16_t compra = ntohs(compra_be);
            uint16_t venta = ntohs(venta_be);

            std::cout << "    - " << nombre << " (" << stock << ")" << " - Compra: " << compra
                      << " - Venta: " << venta << "\n";
        }
    } else {
        std::string linea;
        char c;
        bool primera = true;

        while (true) {
            linea = "";
            while (true) {
                skt.recvall(&c, 1);
                if (c == '\n')
                    break;
                linea += c;
            }

            if (linea.empty())
                break;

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

            std::cout << "    - " << nombre << " (" << stock << ")" << " - Compra: " << compra
                      << " - Venta: " << venta << "\n";
        }
    }
}

void Protocolo::enviar_inventario(uint16_t oro, const std::map<uint8_t, Item>& catalogo,
                                  const std::map<uint8_t, uint16_t>& inventario) {
    if (this->modo == MODE_BINARIO) {
        uint8_t op = OP_INVENTARIO;
        skt.sendall(&op, 1);

        uint16_t oro_be = htons(oro);
        skt.sendall(&oro_be, 2);

        uint16_t cant_items = 0;
        for (const auto& par: inventario) {
            if (par.second > 0 && catalogo.count(par.first)) {
                cant_items++;
            }
        }
        uint16_t cant_be = htons(cant_items);
        skt.sendall(&cant_be, 2);

        std::vector<Item> items;
        for (const auto& par: inventario) {
            if (par.second > 0 && catalogo.count(par.first)) {
                items.push_back(catalogo.at(par.first));
            }
        }
        std::sort(items.begin(), items.end(),
                  [](const Item& a, const Item& b) { return a.nombre < b.nombre; });

        for (const auto& item: items) {
            skt.sendall(&item.id, 1);
            uint16_t stock = htons(inventario.at(item.id));
            skt.sendall(&stock, 2);
        }

    } else {
        std::string primera = "oro:" + std::to_string(oro) + "\n";
        skt.sendall(primera.c_str(), primera.size());

        std::vector<Item> items;
        for (const auto& par: inventario) {
            if (par.second > 0 && catalogo.count(par.first)) {
                items.push_back(catalogo.at(par.first));
            }
        }
        std::sort(items.begin(), items.end(),
                  [](const Item& a, const Item& b) { return a.nombre < b.nombre; });

        for (const auto& item: items) {
            std::string linea = item.nombre + "(" + std::to_string(inventario.at(item.id)) + ")\n";
            skt.sendall(linea.c_str(), linea.size());
        }
        skt.sendall("\n", 1);
    }
}

void Protocolo::recibir_inventario() {
    if (this->modo == MODE_BINARIO) {
        uint8_t op;
        skt.recvall(&op, 1);

        uint16_t oro_be;
        skt.recvall(&oro_be, 2);
        uint16_t oro = ntohs(oro_be);

        uint16_t cant_be;
        skt.recvall(&cant_be, 2);
        uint16_t cant = ntohs(cant_be);

        std::cout << "Inventario:\n";
        std::cout << "    - Oro: " << oro << "\n";

        for (uint16_t i = 0; i < cant; i++) {
            uint8_t id;
            uint16_t stock_be;
            skt.recvall(&id, 1);
            skt.recvall(&stock_be, 2);

            std::string nombre = id_a_nombre(id);
            uint16_t stock = ntohs(stock_be);

            std::cout << "    - " << nombre << " (" << stock << ")\n";
        }
    } else {
        std::string linea;
        char c;
        bool primera = true;

        while (true) {
            linea = "";
            while (true) {
                skt.recvall(&c, 1);
                if (c == '\n')
                    break;
                linea += c;
            }

            if (linea.empty())
                break;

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
}

void Protocolo::enviar_comprar(const std::string& objeto) {
    if (this->modo == MODE_BINARIO) {
        uint8_t op = OP_COMPRAR;
        uint8_t id = nombre_a_id(objeto);
        skt.sendall(&op, 1);
        skt.sendall(&id, 1);
    } else {
        std::string objeto_lower = Utils::a_minusculas(objeto);
        std::string msg = "tienda.comprar:" + objeto_lower + "\n";
        skt.sendall(msg.c_str(), msg.size());
    }
}

void Protocolo::enviar_vender(const std::string& objeto) {
    if (this->modo == MODE_BINARIO) {
        uint8_t op = OP_VENDER;
        uint8_t id = nombre_a_id(objeto);
        skt.sendall(&op, 1);
        skt.sendall(&id, 1);
    } else {
        std::string objeto_lower = Utils::a_minusculas(objeto);
        std::string msg = "tienda.vender:" + objeto_lower + "\n";
        skt.sendall(msg.c_str(), msg.size());
    }
}
