#ifndef SERVER_SERVIDOR_H
#define SERVER_SERVIDOR_H

#include <string>
#include "common_socket.h"
#include "server_tienda.h"

// Encapsula la logica del servidor: escucha conexiones entrantes,
// procesa comandos del cliente y delega en Tienda
class Servidor {
    private:
        Socket aceptador;
        Tienda tienda;
        std::string modo_string;

    public:
        Servidor(const std::string& puerto, const std::string& ruta_csv, const std::string& modo);

        void run();

        Servidor(const Servidor&) = delete;
        Servidor& operator=(const Servidor&) = delete;
};

#endif