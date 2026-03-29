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
#define MODE_BINARIO        0xf0
#define MODE_TEXTO          0xf1

class Protocolo {
    private:
        Socket& skt;
        uint8_t modo;

    public:
        explicit Protocolo(Socket& skt, uint8_t modo);

        void enviar_login(const std::string& username);
        std::string recibir_login();

        void set_modo(uint8_t modo);
        void enviar_modo(bool es_binario);
        uint8_t recibir_modo();

        Protocolo(const Protocolo&) = delete;
        Protocolo& operator=(const Protocolo&) = delete;
};

#endif