#ifndef COMMON_CONSTANTES_H
#define COMMON_CONSTANTES_H

// Cantidad de argumentos esperados
#define ARGS_CLIENTE    4
#define ARGS_SERVIDOR   4

// Indices de argumentos del cliente
#define ARG_CLIENTE_HOST        1
#define ARG_CLIENTE_PUERTO      2
#define ARG_CLIENTE_USERNAME    3

// Indices de argumentos del servidor
#define ARG_SERVIDOR_PUERTO       1
#define ARG_SERVIDOR_CSV          2
#define ARG_SERVIDOR_MODO         3

// Mensajes de error
#define MSG_ERROR_CLIENTE       "Error en cliente: "
#define MSG_ERROR_SERVIDOR      "Error en servidor: "

// Mensajes del servidor
#define MSG_JUGADOR_CONECTADO           "Jugador conectado: "
#define MSG_JUGADOR_DESCONECTADO        "Jugador desconectado: "
#define MSG_JUGADOR_COMPRO              " compro "
#define MSG_JUGADOR_VENDIO              " vendio "
#define MSG_JUGADOR_SIN_ORO             " no tiene suficiente oro para comprar "
#define MSG_JUGADOR_SIN_STOCK_TIENDA    " intento comprar "
#define MSG_SIN_STOCK_SUFIJO            " pero no habia stock disponible\n"
#define MSG_JUGADOR_SIN_STOCK_INV       " no tiene stock de "
#define MSG_VENDER_SUFIJO               " para vender\n"
#define MSG_EL_JUGADOR                  "El jugador "

// Strings de modo
#define STR_MODO_BINARIO    "binario"
#define STR_MODO_TEXTO      "texto"

// Modos de protocolo
#define MODE_BINARIO 0xf0
#define MODE_TEXTO 0xf1

// Comandos ingresados por el usuario
#define CMD_SALIR        "salir"
#define CMD_TIENDA       "tienda"
#define CMD_INVENTARIO   "inventario"
#define CMD_COMPRAR      "comprar"
#define CMD_VENDER       "vender"

// Comandos de texto del protocolo
#define CMD_TEXTO_TIENDA_CONTENIDO    "tienda.contenido"
#define CMD_TEXTO_TIENDA_INVENTARIO   "inventario.contenido"
#define CMD_TEXTO_TIENDA_COMPRAR      "tienda.comprar"
#define CMD_TEXTO_TIENDA_VENDER       "tienda.vender"

// Nombres de objetos
#define NOMBRE_ESPADA           "Espada"
#define NOMBRE_ARCO_COMPUESTO   "Arco compuesto"
#define NOMBRE_FLAUTA_ELFICA    "Flauta elfica"
#define NOMBRE_VARA_FRESNO      "Vara de fresno"
#define NOMBRE_ARMADURA_HIERRO  "Armadura de hierro"

// Nombres en minuscula para comparacion
#define NOMBRE_LOWER_ESPADA           "espada"
#define NOMBRE_LOWER_ARCO_COMPUESTO   "arco compuesto"
#define NOMBRE_LOWER_FLAUTA_ELFICA    "flauta elfica"
#define NOMBRE_LOWER_VARA_FRESNO      "vara de fresno"
#define NOMBRE_LOWER_ARMADURA_HIERRO  "armadura de hierro"

// IDs de objetos
#define ID_ESPADA 0x00
#define ID_ARCO_COMPUESTO 0x11
#define ID_FLAUTA_ELFICA 0x29
#define ID_VARA_FRESNO 0x30
#define ID_ARMADURA_HIERRO 0x44

// Codigos de operacion
#define OP_LOGIN 0x01
#define OP_TIENDA 0x10
#define OP_INVENTARIO 0x20
#define OP_COMPRAR 0x11
#define OP_VENDER 0x12
#define OP_SALIR 0x00

// Codigo descoonocido
#define OP_DESCONOCIDO      0xFF

// Header impresion
#define STR_TIENDA          "Tienda:\n"
#define STR_INVENTARIO      "Inventario:\n"
#define STR_ORO_PREFIJO     "oro:"
#define STR_GUION_ORO       "    - Oro: "

#endif // COMMON_CONSTANTES_H