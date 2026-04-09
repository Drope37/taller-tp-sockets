#ifndef COMMON_ITEM_H
#define COMMON_ITEM_H

#include <cstdint>
#include <string>

// Representa un objeto del juego con su ID, nombre, stock y precios
struct Item {
    uint8_t id;
    std::string nombre;
    uint16_t stock;
    uint16_t precio_compra;
    uint16_t precio_venta;
};

#endif
