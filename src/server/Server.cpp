/*
    Clase Server
    Implementa los métodos del header "Server.h"
*/

#include "Server.h" //Header del servidor
#include <unistd.h> //Manejo de sockets

usings namespace std;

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
    for(auto& thr : clients){
        if(thr.joinable())
            thr.join();
    }
}

/*
    Implementación de setupSocket
    Prepara el socket del servidor
*/
void Server::setupSocket(){
    //Crea el socket
    sFd = socket(AF_INET, SOCK_STREAM, 0)
    if(sFd == 0)
        exit(1);
    
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(port);

    //Asocia el socket al puerto
    if(bind(client, (struct sockaddr*)&address, sizeof(address)) < 0){
        close(sFd);
        exit(1);
    }

    //Escucha para las conexiones entrantes
    if(listen(sFd, 64) < 0){
        close(sFd);
        exit(1);
    }
}

void Server::acceptClients(){
    while(true){
        int newSocket = accept(sFd, (struct sockaddr*)&address, (socklen_t*)&addrLen);
        if(newSocket < 0){
            close(sFd);
            exit(1);
        }
        clients.emplace_back(&Server::handleClient, this, newSocket);
    }
}

Server::handleClient(int clientSocket){
    char buffer[1024] = {0};
    int bytesRead = read(clientSocket, buffer, sizeof(buffer));

    if (bytesRead > 0) {
        string receivedMessage(buffer, bytesRead);
        string responseMessage = "Servidor recibió: " + receivedMessage;
        sendMessage(clientSocket, responseMessage);
    }

    close(clientSocket);
}

void Server::sendMessage(int client_socket, const string& message) {
    send(client_socket, message.c_str(), message.length(), 0);
}

void Server::start(){
    acceptClients();
}