#include "common_protocol.h"
#include <arpa/inet.h>
#include <string>
#include <vector>

Protocolo::Protocolo(Socket& skt, uint8_t modo) : skt(skt), modo(modo) {}

void Protocolo::enviar_login(const std::string& username) {
    uint8_t op = OP_LOGIN;
    skt.sendall(&op, 1);

    uint16_t len = htons((uint16_t)username.size());
    skt.sendall(&len, 2);

    skt.sendall(username.c_str(), username.size());
}

std::string Protocolo::recibir_login() {
    uint8_t op;
    skt.recvall(&op, 1);

    uint16_t len_be;
    skt.recvall(&len_be, 2);
    uint16_t len = ntohs(len_be);

    std::vector<char> buffer(len);
    skt.recvall(buffer.data(), len);

    return std::string(buffer.begin(), buffer.end());
}

void Protocolo::set_modo(uint8_t modo) {
    this->modo = modo;
}

void Protocolo::enviar_modo(bool es_binario) {
    uint8_t modo = es_binario ? MODE_BINARIO : MODE_TEXTO;
    skt.sendall(&modo, 1);
}

uint8_t Protocolo::recibir_modo() {
    uint8_t modo;
    skt.recvall(&modo, 1);
    return modo;
}