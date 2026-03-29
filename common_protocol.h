#ifndef COMMON_PROTOCOL_H
#define COMMON_PROTOCOL_H

#include <string>
#include <map>
#include <vector>
#include <cstdint>
#include "common_socket.h"
#include "common_item.h"

#define ID_ESPADA           0x00
#define ID_ARCO_COMPUESTO   0x11
#define ID_FLAUTA_ELFICA    0x29
#define ID_VARA_FRESNO      0x30
#define ID_ARMADURA_HIERRO  0x44

#define OP_LOGIN            0x01
#define OP_TIENDA           0x10
#define OP_INVENTARIO       0x20
#define OP_COMPRAR          0x11
#define OP_VENDER           0x12
#define OP_SALIR            0x00
#define MODE_BINARIO        0xf0
#define MODE_TEXTO          0xf1

class Protocolo {
    private:
        Socket& skt;
        uint8_t modo;

        uint8_t nombre_a_id(const std::string& nombre);
        std::string id_a_nombre(uint8_t id);

    public:
        explicit Protocolo(Socket& skt, uint8_t modo);

        void enviar_login(const std::string& username);
        std::string recibir_login();

        void set_modo(uint8_t modo);
        void enviar_modo(bool es_binario);
        uint8_t recibir_modo();

        uint8_t recibir_comando(std::string& argumento);

        void enviar_pedido_tienda();
        void enviar_pedido_inventario();

        void enviar_tienda(const std::map<uint8_t, Item>& catalogo);
        void recibir_tienda();

        void enviar_inventario(uint16_t oro, const std::map<uint8_t, Item>& catalogo,
                                const std::map<uint8_t, uint16_t>& inventario);
        void recibir_inventario();

        void enviar_comprar(const std::string& objeto);
        void enviar_vender(const std::string& objeto);

        Protocolo(const Protocolo&) = delete;
        Protocolo& operator=(const Protocolo&) = delete;
};

#endif