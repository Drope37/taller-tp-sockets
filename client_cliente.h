#ifndef CLIENT_CLIENTE_H
#define CLIENT_CLIENTE_H

#include <string>
#include "common_socket.h"
#include "common_protocol.h"

class Cliente {
    private:
        Socket skt;
        Protocolo protocolo;
        std::string username;

    public:
        Cliente(const std::string& host, const std::string& puerto, const std::string& username);

        void run();

        Cliente(const Cliente&) = delete;
        Cliente& operator=(const Cliente&) = delete;

};

#endif