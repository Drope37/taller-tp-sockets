#ifndef COMMON_PROTOCOL_H
#define COMMON_PROTOCOL_H

#include <string>
#include <map>
#include <vector>
#include <cstdint>
#include "common_socket.h"

#define ID_ESPADA           0x00
#define ID_ARCO_COMPUESTO   0x11
#define ID_FLAUTA_ELFICA    0x29
#define ID_VARA_FRESNO      0x30
#define ID_ARMADURA_HIERRO  0x44

#define OP_LOGIN            0x01
#define OP_TIENDA           0x10
#define OP_COMPRAR          0x11
#define OP_VENDER           0x12
#define OP_INVENTARIO       0x20
#define MODE_BINARIO        0xf0
#define MODE_TEXTO          0xf1

struct Item {
    uint8_t id;
    std::string nombre;
    uint16_t stack;
    uint16_t precio_compra;
    uint16_t precio_venta;
};

class Protocolo {
    private:
        Socket& skt;

    public:
        explicit Protocolo(Socket& skt);

        void enviar_login(const std::string& username);
        void recibir_configuracion(bool& es_binario);

        Protocolo(const Protocolo&) = delete;
        Protocolo& operator=(const Protocolo&) = delete;
};

#endif