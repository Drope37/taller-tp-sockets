#include "server_servidor.h"

#include <iostream>
#include <stdexcept>

#include "../common_src/common_protocol.h"
#include "../common_src/constantes.h"

Servidor::Servidor(const std::string& puerto, const std::string& ruta_csv, const std::string& modo):
        aceptador(puerto.c_str()), tienda(ruta_csv), modo_string(modo) {
    if (modo != STR_MODO_BINARIO && modo != STR_MODO_TEXTO) {
        throw std::invalid_argument("Modo invalido: debe ser 'binario' o 'texto'");
    }
}

void Servidor::run() {
    bool es_binario = (modo_string == STR_MODO_BINARIO);
    uint8_t modo = es_binario ? MODE_BINARIO : MODE_TEXTO;

    Socket peer = aceptador.accept();
    Protocolo protocolo(peer, modo);
    std::string username = protocolo.recibir_login();
    std::cout << MSG_JUGADOR_CONECTADO << username << "\n";

    protocolo.enviar_modo(es_binario);
    std::string argumento;
    bool running = true;
    while (running) {
        uint8_t op = protocolo.recibir_comando(argumento);
        switch (op) {
            case OP_TIENDA:
                protocolo.enviar_tienda(tienda.obtener_catalogo());
                break;
            case OP_INVENTARIO:
                protocolo.enviar_inventario(tienda.obtener_oro(), tienda.obtener_catalogo(),
                                            tienda.obtener_inventario());
                break;
            case OP_COMPRAR: {
                std::string nombre_compra;
                ResultadoCompraVenta resultado_compra =
                        tienda.comprar_por_nombre(argumento, nombre_compra);
                if (resultado_compra == EXITO) {
                    std::cout << MSG_EL_JUGADOR << username << MSG_JUGADOR_COMPRO << nombre_compra << "\n";
                } else if (resultado_compra == ORO_INSUFICIENTE) {
                    std::cout << MSG_EL_JUGADOR << username
                              << MSG_JUGADOR_SIN_ORO << nombre_compra << "\n";
                } else if (resultado_compra == STOCK_TIENDA_INSUFICIENTE) {
                    std::cout << MSG_EL_JUGADOR << username << MSG_JUGADOR_SIN_STOCK_TIENDA << nombre_compra
                              << " pero no habia stock disponible\n";
                }
                break;
            }
            case OP_VENDER: {
                std::string nombre_venta;
                ResultadoCompraVenta resultado_venta =
                        tienda.vender_por_nombre(argumento, nombre_venta);
                if (resultado_venta == EXITO) {
                    std::cout << MSG_EL_JUGADOR << username << MSG_JUGADOR_VENDIO << nombre_venta << "\n";
                } else if (resultado_venta == STOCK_JUGADOR_INSUFICIENTE) {
                    std::cout << MSG_EL_JUGADOR << username << MSG_JUGADOR_SIN_STOCK_INV << nombre_venta
                              << MSG_VENDER_SUFIJO;
                }
                break;
            }
            case OP_SALIR:
                running = false;
                std::cout << MSG_JUGADOR_DESCONECTADO << username << "\n";
                break;
            default:
                break;
        }
    }
}
