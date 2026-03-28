#include "common_protocol.h"
#include <arpa/inet.h>
#include <string>
#include <vector>
#include <iostream>

Protocolo::Protocolo(Socket& skt) : skt(skt) {}

void Protocolo::enviar_login(const std::string& username) {
    uint8_t op = OP_LOGIN;
    skt.sendall(&op, 1);

    uint16_t len = htons((uint16_t)username.size());
    skt.sendall(&len, 2);

    skt.sendall(username.c_str(), username.size());
}

void Protocolo::recibir_configuracion(bool& es_binario) {
    uint8_t mode = 0;
    skt.recvall(&mode, 1);
    es_binario = (mode == MODE_BINARIO);
}