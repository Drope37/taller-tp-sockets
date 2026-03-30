# Argentun - PoC Sockets

## Desccripción
Implementación de un sistema cliente-servidor para el juego Argentum
El servidor atiende a un cliente que puede consultar y modificar una tienda de objetos mediante comandos por terminal. Soporta protocolo binario y de texto

## Compilación
```
make -f MakefileSockets
```

## Ejecución
Servidor:
```
./server <puerto> <archivo_tienda> <binario|texto>
```

Cliente:
```
./client <hostname> <puerto> <username>
```

## Creditos
La clase `Socket` fue tomada del repositorio de la cátedra:
https://github.com/eldipa/sockets-en-cpp