#ifndef COMMON_PROTOCOL_H
#define COMMON_PROTOCOL_H

#include <cstdint>
#include <map>
#include <string>
#include <vector>

#include "common_item.h"
#include "common_socket.h"
#include "constantes.h"

// Encapsula la serializacion y deserializacion de mensajes entre
// cliente y servidor. Soporta protocolo binario (MODE_BINARIO) y de texto (MODE_TEXTO)
class Protocolo {
private:
    Socket skt;
    uint8_t modo;

    uint8_t nombre_a_id(const std::string& nombre);
    std::string id_a_nombre(uint8_t id);

    std::vector<Item> items_inventario_ordenados(
            const std::map<uint8_t, Item>& catalogo,
            const std::map<uint8_t, uint16_t>& inventario) const;
    void enviar_inventario_binario(uint16_t oro, const std::map<uint8_t, Item>& catalogo,
                                   const std::map<uint8_t, uint16_t>& inventario);
    void enviar_inventario_texto(uint16_t oro, const std::map<uint8_t, Item>& catalogo,
                                 const std::map<uint8_t, uint16_t>& inventario);

    void recibir_tienda_binario();
    void recibir_tienda_texto();

    void recibir_inventario_binario();
    void recibir_inventario_texto();

    uint8_t recibir_comando_binario(std::string& argumento);
    uint8_t recibir_comando_texto(std::string& argumento);

    void enviar_tienda_binario(const std::vector<Item>& items);
    void enviar_tienda_texto(const std::vector<Item>& items);

public:
    explicit Protocolo(Socket skt, uint8_t modo);

    // Envia el mensaje de login al servidor con el formato: 0x01 <len> <username>
    void enviar_login(const std::string& username);
    std::string recibir_login();

    void set_modo(uint8_t modo);
    void enviar_modo(bool es_binario);
    // Recibe el modo de protocolo enviado por el servidor (MODE_BINARIO o MODE_TEXTO)
    uint8_t recibir_modo();

    // Recibe un comando del cliente y devuelve su codigo de operación
    // Si el comando tiene argumento (comprar/vender), lo guarda en 'argumento'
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
