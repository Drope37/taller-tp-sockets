#include <iostream>
#include <string>
#include <vector>
#include "common_socket.h"
#include "common_protocol.h"
#include "server_tienda.h"

int main(int argc, char* argv[]) {
    if (argc != 4) {
        std::cerr << "Uso: ./server <puerto> <archivo_tienda> <binario/texto>\n";
        return 1;
    }

    try {
        std::string puerto = argv[1];
        std::string ruta_csv = argv[2];
        std::string modo_str = argv[3];
        bool es_binario = (modo_str == "binario");
        uint8_t modo = es_binario ? MODE_BINARIO : MODE_TEXTO;

        Tienda tienda(ruta_csv);

        Socket aceptador(puerto.c_str());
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
                    protocolo.enviar_inventario(tienda.obtener_oro(),
                                                tienda.obtener_catalogo(),
                                                tienda.obtener_inventario());
                    break;
                case OP_COMPRAR: {
                    std::string nombre_compra;
                    ResultadoCompraVenta resultado_compra = tienda.comprar_por_nombre(argumento, nombre_compra);
                    if (resultado_compra == EXITO) {
                        std::cout << "El jugador " << username << " compró " << nombre_compra << "\n";
                    } else if (resultado_compra == ORO_INSUFICIENTE) {
                        std::cout << "El jugador " << username << " no tiene suficiente oro para comprar " << nombre_compra << "\n";
                    } else if (resultado_compra == STOCK_TIENDA_INSUFICIENTE) {
                        std::cout << "El jugador " << username << " intentó comprar " << nombre_compra << " pero no habia stock disponible\n";
                    }
                    break;
                }
                case OP_VENDER: {
                    std::string nombre_venta;
                    ResultadoCompraVenta resultado_venta = tienda.vender_por_nombre(argumento, nombre_venta);
                    if (resultado_venta == EXITO) {
                        std::cout << "El jugador " << username << " vendió " << nombre_venta << "\n";
                    } else if (resultado_venta == STOCK_JUGADOR_INSUFICIENTE) {
                        std::cout << "El jugador " << username << " no tiene stock de " << nombre_venta << " para vender\n";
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

        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Error en servidor: " << e.what() << "\n";
        return 1;
    }
}