#include "server_servidor.h"

#include <iostream>
#include <stdexcept>

#include "../common_src/common_protocol.h"

Servidor::Servidor(const std::string& puerto, const std::string& ruta_csv, const std::string& modo):
        aceptador(puerto.c_str()), tienda(ruta_csv), modo_string(modo) {
    if (modo != "binario" && modo != "texto") {
        throw std::invalid_argument("Modo invalido: debe ser 'binario' o 'texto'");
    }
}

void Servidor::run() {
    bool es_binario = (modo_string == "binario");
    uint8_t modo = es_binario ? MODE_BINARIO : MODE_TEXTO;

    Socket peer = aceptador.accept();
    Protocolo protocolo(peer, modo);
    std::string username = protocolo.recibir_login();
    std::cout << "Jugador conectado: " << username << "\n";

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
                    std::cout << "El jugador " << username << " compro " << nombre_compra << "\n";
                } else if (resultado_compra == ORO_INSUFICIENTE) {
                    std::cout << "El jugador " << username
                              << " no tiene suficiente oro para comprar " << nombre_compra << "\n";
                } else if (resultado_compra == STOCK_TIENDA_INSUFICIENTE) {
                    std::cout << "El jugador " << username << " intento comprar " << nombre_compra
                              << " pero no habia stock disponible\n";
                }
                break;
            }
            case OP_VENDER: {
                std::string nombre_venta;
                ResultadoCompraVenta resultado_venta =
                        tienda.vender_por_nombre(argumento, nombre_venta);
                if (resultado_venta == EXITO) {
                    std::cout << "El jugador " << username << " vendio " << nombre_venta << "\n";
                } else if (resultado_venta == STOCK_JUGADOR_INSUFICIENTE) {
                    std::cout << "El jugador " << username << " no tiene stock de " << nombre_venta
                              << " para vender\n";
                }
                break;
            }
            case OP_SALIR:
                running = false;
                std::cout << "Jugador desconectado: " << username << "\n";
                break;
            default:
                break;
        }
    }
}
