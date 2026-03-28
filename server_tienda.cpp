#include "server_tienda.h"
#include <fstream>
#include <sstream>
#include <iostream>

Tienda::Tienda(const std::string& ruta_csv) : oro_jugador(500) {
    std::ifstream archivo(ruta_csv);
    if (!archivo.is_open()) {
        return;
    }

    std::string linea;
    while (std::getline(archivo, linea)) {
        if (linea.empty()) continue;

        std::stringstream ss(linea);
        std::string s_id, nombre, s_stock, s_compra, s_venta;

        std::getline(ss, s_id, ',');
        std::getline(ss, nombre, ',');
        std::getline(ss, s_stock, ',');
        std::getline(ss, s_compra, ',');
        std::getline(ss, s_venta, ',');

        uint8_t id = (uint8_t)std::stoul(s_id, nullptr, 16);
        Item item = {
            id,
            nombre,
            (uint16_t)std::stoul(s_stock),
            (uint16_t)std::stoul(s_compra),
            (uint16_t)std::stoul(s_venta)
        };
        items[item.id] = item;
    }
}