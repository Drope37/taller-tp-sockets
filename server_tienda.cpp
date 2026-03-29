#include "server_tienda.h"
#include <fstream>
#include <sstream>
#include <algorithm>

Tienda::Tienda(const std::string& ruta_csv) : oro_jugador(500) {
    std::ifstream archivo(ruta_csv);
    if (!archivo.is_open()) return;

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

        uint8_t id = (uint8_t)std::stoul(s_id);
        Item item = {
            id,
            nombre,
            (uint16_t)std::stoul(s_stock),
            (uint16_t)std::stoul(s_compra),
            (uint16_t)std::stoul(s_venta)
        };
        catalogo[id] = item;
    }
}

std::string Tienda::a_minusculas(const std::string& s) {
    std::string result = s;
    std::transform(result.begin(), result.end(), result.begin(), ::tolower);
    return result;
}

ResultadoCompraVenta Tienda::comprar_por_id(uint8_t id, std::string& nombre_out) {
    if (catalogo.find(id) == catalogo.end()) return OBJETO_INVALIDO;

    Item& item = catalogo[id];
    nombre_out = item.nombre;

    if (item.stock == 0) return STOCK_TIENDA_INSUFICIENTE;
    if (oro_jugador < item.precio_compra) return ORO_INSUFICIENTE;

    item.stock--;
    oro_jugador -= item.precio_compra;
    inventario_jugador[id]++;

    return EXITO;
}

ResultadoCompraVenta Tienda::vender_por_id(uint8_t id, std::string& nombre_out) {
    if (catalogo.find(id) == catalogo.end()) return OBJETO_INVALIDO;
    if (inventario_jugador.find(id) == inventario_jugador.end() || inventario_jugador.at(id) == 0) {
        nombre_out = catalogo[id].nombre;
        return STOCK_JUGADOR_INSUFICIENTE;
    }

    Item& item = catalogo[id];
    nombre_out = item.nombre;

    item.stock++;
    oro_jugador += item.precio_venta;
    inventario_jugador[id]--;

    return EXITO;
}

ResultadoCompraVenta Tienda::comprar_por_nombre(const std::string& nombre, std::string& nombre_out) {
    std::string nombre_lower = a_minusculas(nombre);

    for (auto& par : catalogo) {
        std::string cat_lower = par.second.nombre;
        std::transform(cat_lower.begin(), cat_lower.end(), cat_lower.begin(), ::tolower);
        if (cat_lower == nombre_lower) {
            nombre_out = par.second.nombre;
            return comprar_por_id(par.first, nombre_out);
        }
    }
    return OBJETO_INVALIDO;
}

ResultadoCompraVenta Tienda::vender_por_nombre(const std::string& nombre, std::string& nombre_out) {
    std::string nombre_lower = a_minusculas(nombre);
    
    for (auto& par : catalogo) {
        std::string cat_lower = par.second.nombre;
        std::transform(cat_lower.begin(), cat_lower.end(), cat_lower.begin(), ::tolower);
        if (cat_lower == nombre_lower) {
            nombre_out = par.second.nombre;
            return vender_por_id(par.first, nombre_out);
        }
    }
    return OBJETO_INVALIDO;
}

uint16_t Tienda::obtener_oro() const { return oro_jugador; }

const std::map<uint8_t, Item>& Tienda::obtener_catalogo() const { return catalogo; }

std::map<uint8_t, uint16_t> Tienda::obtener_inventario() const { return inventario_jugador; }