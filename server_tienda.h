#ifndef SERVER_TIENDA_H
#define SERVER_TIENDA_H

#include <string>
#include <map>
#include "common_item.h"

enum ResultadoCompraVenta {
    EXITO,
    ORO_INSUFICIENTE,
    STOCK_TIENDA_INSUFICIENTE,
    STOCK_JUGADOR_INSUFICIENTE,
    OBJETO_INVALIDO
};

// Representa la tienda del juego y el inventario del jugador
// Lee los objetos disponibles desde un archivo CSV al construirse
class Tienda {
    private:
        std::map<uint8_t, Item> catalogo;
        uint16_t oro_jugador;
        std::map<uint8_t, uint16_t> inventario_jugador;

        static std::string a_minusculas(const std::string& str);

        ResultadoCompraVenta comprar_por_id(uint8_t id_objeto, std::string& nombre_out);
        ResultadoCompraVenta vender_por_id(uint8_t id_objeto, std::string& nombre_out);

    public:
        explicit Tienda(const std::string& ruta_csv);

        ResultadoCompraVenta comprar_por_nombre(const std::string& nombre, std::string& nombre_out);
        ResultadoCompraVenta vender_por_nombre(const std::string& nombre, std::string& nombre_out);

        uint16_t obtener_oro() const;
        const std::map<uint8_t, Item>& obtener_catalogo() const;
        std::map<uint8_t, uint16_t> obtener_inventario() const;

        Tienda(const Tienda&) = delete;
        Tienda& operator=(const Tienda&) = delete;
};

#endif