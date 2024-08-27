/*
    Clase Server
    Implementa los métodos del header "Server.h"
*/

#include "Server.h"
#include <iostream>
#include <cstring>
#include <unistd.h>
#include <cstdlib> 

/*
    Implementación del constructor
    Se recibe un entero que tomará el valor del puerto
    Se toma el espacio que utilizaremos para la dirección de memoria
*/
Server::Server(int port) : port(port){
    addrlen = sizeof(adress);
    setupSocket();
}

/*
    Implementación del destructor
    Cierra el servidor asegurandose de que
    los clientes terminaron de ejecutarse
*/
Server::~Server(){
    close(sFd);
    for(auto& thr : cThreads){
        if(thr.joinable())
            thr.join();
    }
}
