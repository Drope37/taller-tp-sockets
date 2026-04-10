#include "common_protocol.h"

#include <algorithm>
#include <iostream>
#include <map>
#include <string>
#include <utility>
#include <vector>

#include <arpa/inet.h>

#include "common_utils.h"

Protocolo::Protocolo(Socket skt, uint8_t modo): skt(std::move(skt)), modo(modo) {}

uint8_t Protocolo::nombre_a_id(const std::string& nombre) {
    static const std::map<std::string, uint8_t> tabla = {
            {NOMBRE_LOWER_ESPADA, ID_ESPADA},
            {NOMBRE_LOWER_ARCO_COMPUESTO, ID_ARCO_COMPUESTO},
            {NOMBRE_LOWER_FLAUTA_ELFICA, ID_FLAUTA_ELFICA},
            {NOMBRE_LOWER_VARA_FRESNO, ID_VARA_FRESNO},
            {NOMBRE_LOWER_ARMADURA_HIERRO, ID_ARMADURA_HIERRO}};
    auto it = tabla.find(nombre);
    if (it != tabla.end())
        return it->second;
    return OP_DESCONOCIDO;
}

std::string Protocolo::id_a_nombre(uint8_t id) {
    static const std::map<uint8_t, std::string> tabla = {
            {ID_ESPADA, NOMBRE_ESPADA},
            {ID_ARCO_COMPUESTO, NOMBRE_ARCO_COMPUESTO},
            {ID_FLAUTA_ELFICA, NOMBRE_FLAUTA_ELFICA},
            {ID_VARA_FRESNO, NOMBRE_VARA_FRESNO},
            {ID_ARMADURA_HIERRO, NOMBRE_ARMADURA_HIERRO}};
    auto it = tabla.find(id);
    if (it != tabla.end())
        return it->second;
    return "";
}

std::vector<Item> Protocolo::items_inventario_ordenados(
        const std::map<uint8_t, Item>& catalogo,
        const std::map<uint8_t, uint16_t>& inventario) const {
    std::vector<Item> items;
    for (const auto& par: inventario) {
        if (par.second > 0 && catalogo.count(par.first)) {
            items.push_back(catalogo.at(par.first));
        }
    }
    std::sort(items.begin(), items.end(),
              [](const Item& a, const Item& b) { return a.nombre < b.nombre; });
    return items;
}

void Protocolo::enviar_inventario_binario(uint16_t oro, const std::map<uint8_t, Item>& catalogo,
                                          const std::map<uint8_t, uint16_t>& inventario) {
    uint8_t op = OP_INVENTARIO;
    skt.sendall(&op, 1);
    uint16_t oro_be = htons(oro);
    skt.sendall(&oro_be, 2);

    std::vector<Item> items = items_inventario_ordenados(catalogo, inventario);
    uint16_t cant_be = htons((uint16_t)items.size());
    skt.sendall(&cant_be, 2);

    for (const auto& item: items) {
        skt.sendall(&item.id, 1);
        uint16_t stock = htons(inventario.at(item.id));
        skt.sendall(&stock, 2);
    }
}

void Protocolo::enviar_inventario_texto(uint16_t oro, const std::map<uint8_t, Item>& catalogo,
                                        const std::map<uint8_t, uint16_t>& inventario) {
    std::string primera = std::string(STR_ORO_PREFIJO) + std::to_string(oro) + "\n";
    skt.sendall(primera.c_str(), primera.size());

    std::vector<Item> items = items_inventario_ordenados(catalogo, inventario);
    for (const auto& item: items) {
        std::string linea = item.nombre + "(" + std::to_string(inventario.at(item.id)) + ")\n";
        skt.sendall(linea.c_str(), linea.size());
    }
    skt.sendall("\n", 1);
}

void Protocolo::recibir_tienda_binario() {
    uint8_t op;
    skt.recvall(&op, 1);

    uint16_t cant_be;
    skt.recvall(&cant_be, 2);
    uint16_t cant = ntohs(cant_be);

    std::cout << STR_TIENDA;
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
}

void Protocolo::recibir_tienda_texto() {
    std::string linea;
    char c;
    bool primera = true;

    bool hay_mas = true;
    while (hay_mas) {
        linea = "";
        bool leyendo_linea = true;
        while (leyendo_linea) {
            skt.recvall(&c, 1);
            if (c == '\n') {
                leyendo_linea = false;
            } else {
                linea += c;
            }
        }
        hay_mas = !linea.empty();
        if (hay_mas) {
            if (primera) {
                std::cout << STR_TIENDA;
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

void Protocolo::recibir_inventario_binario() {
    uint8_t op;
    skt.recvall(&op, 1);

    uint16_t oro_be;
    skt.recvall(&oro_be, 2);
    uint16_t oro = ntohs(oro_be);

    uint16_t cant_be;
    skt.recvall(&cant_be, 2);
    uint16_t cant = ntohs(cant_be);

    std::cout << STR_INVENTARIO;
    std::cout << STR_GUION_ORO << oro << "\n";

    for (uint16_t i = 0; i < cant; i++) {
        uint8_t id;
        uint16_t stock_be;
        skt.recvall(&id, 1);
        skt.recvall(&stock_be, 2);

        std::string nombre = id_a_nombre(id);
        uint16_t stock = ntohs(stock_be);

        std::cout << "    - " << nombre << " (" << stock << ")\n";
    }
}

void Protocolo::recibir_inventario_texto() {
    std::string linea;
    char c;
    bool primera = true;

    bool hay_mas = true;
    while (hay_mas) {
        linea = "";
        bool leyendo_linea = true;
        while (leyendo_linea) {
            skt.recvall(&c, 1);
            if (c == '\n') {
                leyendo_linea = false;
            } else {
                linea += c;
            }
        }
        hay_mas = !linea.empty();
        if (hay_mas) {
            if (primera) {
                std::cout << STR_INVENTARIO;
                primera = false;
            }

            if (linea.substr(0, 4) == STR_ORO_PREFIJO) {
                std::cout << STR_GUION_ORO << linea.substr(4) << "\n";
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

uint8_t Protocolo::recibir_comando_binario(std::string& argumento) {
    uint8_t op;
    int r = skt.recvall(&op, 1);
    if (r == 0) {
        argumento = "";
        return OP_SALIR;
    }

    if (op == OP_COMPRAR || op == OP_VENDER) {
        uint8_t id;
        skt.recvall(&id, 1);
        argumento = id_a_nombre(id);
    } else {
        argumento = "";
    }

    return op;
}

uint8_t Protocolo::recibir_comando_texto(std::string& argumento) {
    std::string linea;
    char c;
    bool leyendo = true;
    while (leyendo) {
        int r = skt.recvall(&c, 1);
        if (r == 0) {
            argumento = "";
            return OP_SALIR;
        }
        if (c == '\n') {
            leyendo = false;
        } else {
            linea += c;
        }
    }

    size_t pos = linea.find(':');
    if (pos == std::string::npos) {
        if (linea == CMD_TEXTO_TIENDA_CONTENIDO) {
            argumento = "";
            return OP_TIENDA;
        } else if (linea == CMD_TEXTO_TIENDA_INVENTARIO) {
            argumento = "";
            return OP_INVENTARIO;
        }
    } else {
        std::string cmd = linea.substr(0, pos);
        argumento = linea.substr(pos + 1);

        if (cmd == CMD_TEXTO_TIENDA_COMPRAR) {
            return OP_COMPRAR;
        } else if (cmd == CMD_TEXTO_TIENDA_VENDER) {
            return OP_VENDER;
        }
    }
    return OP_DESCONOCIDO;
}

void Protocolo::enviar_tienda_binario(const std::vector<Item>& items) {
    uint8_t op = OP_TIENDA;
    skt.sendall(&op, 1);

    uint16_t cant_be = htons((uint16_t)items.size());
    skt.sendall(&cant_be, 2);

    for (const auto& item: items) {
        skt.sendall(&item.id, 1);
        uint16_t stock = htons(item.stock);
        uint16_t compra = htons(item.precio_compra);
        uint16_t venta = htons(item.precio_venta);
        skt.sendall(&stock, 2);
        skt.sendall(&compra, 2);
        skt.sendall(&venta, 2);
    }
}

void Protocolo::enviar_tienda_texto(const std::vector<Item>& items) {
    for (const auto& item: items) {
        std::string linea = item.nombre + "(" + std::to_string(item.stock) + ")," +
                            std::to_string(item.precio_compra) + "," +
                            std::to_string(item.precio_venta) + "\n";
        skt.sendall(linea.c_str(), linea.size());
    }
    skt.sendall("\n", 1);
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
        return recibir_comando_binario(argumento);
    } else {
        return recibir_comando_texto(argumento);
    }
    return OP_DESCONOCIDO;
}

void Protocolo::enviar_pedido_tienda() {
    if (this->modo == MODE_BINARIO) {
        uint8_t op = OP_TIENDA;
        skt.sendall(&op, 1);
    } else {
        std::string msg = std::string(CMD_TEXTO_TIENDA_CONTENIDO) + "\n";
        skt.sendall(msg.c_str(), msg.size());
    }
}

void Protocolo::enviar_pedido_inventario() {
    if (this->modo == MODE_BINARIO) {
        uint8_t op = OP_INVENTARIO;
        skt.sendall(&op, 1);
    } else {
        std::string msg = std::string(CMD_TEXTO_TIENDA_INVENTARIO) + "\n";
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
        enviar_tienda_binario(items);
    } else {
        enviar_tienda_texto(items);
    }
}

void Protocolo::recibir_tienda() {
    if (this->modo == MODE_BINARIO) {
        recibir_tienda_binario();
    } else {
        recibir_tienda_texto();
    }
}

void Protocolo::enviar_inventario(uint16_t oro, const std::map<uint8_t, Item>& catalogo,
                                  const std::map<uint8_t, uint16_t>& inventario) {
    if (this->modo == MODE_BINARIO) {
        enviar_inventario_binario(oro, catalogo, inventario);
    } else {
        enviar_inventario_texto(oro, catalogo, inventario);
    }
}

void Protocolo::recibir_inventario() {
    if (this->modo == MODE_BINARIO) {
        recibir_inventario_binario();
    } else {
        recibir_inventario_texto();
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
        std::string msg = std::string(CMD_TEXTO_TIENDA_COMPRAR) + ":" + objeto_lower + "\n";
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
        std::string msg = std::string(CMD_TEXTO_TIENDA_VENDER) + ":" + objeto_lower + "\n";
        skt.sendall(msg.c_str(), msg.size());
    }
}
