#ifndef SERVER_TIENDA_H
#define SERVER_TIENDA_H

#include <string>
#include <map>
#include <vector>
#include "common_protocol.h"

class Tienda {
    private:
        std::map<uint8_t, Item> items;
        uint16_t oro_jugador;
        std::map<uint8_t, uint16_t> inventario;

    public:
        explicit Tienda(const std::string& ruta_csv);



        Tienda(const Tienda&) = delete;
        Tienda& operator=(const Tienda&) = delete;
};

#endif