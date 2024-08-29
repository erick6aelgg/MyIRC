/*
    Clase Server
    Implementa los métodos del header "Server.h"
*/

#include "Server.h" //Header del servidor
#include <unistd.h> //Manejo de sockets
#include <stdexcept> //Manejo de sockets
#include <iostream>

using namespace std;

/*
    Implementación del constructor
    Se recibe un entero que tomará el valor del puerto
    Se toma el espacio que utilizaremos para la dirección de memoria
*/
Server::Server(int port) : port(port){
    //Crea el socket
    serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if(serverSocket < 0)
        throw runtime_error("Error al crear el socket");
    
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_addr.s_addr = INADDR_ANY;
    serverAddress.sin_port = htons(port);

    //Asocia el socket al puerto
    if(bind(serverSocket, (struct sockaddr*)&serverAddress, sizeof(serverAddress)) < 0){
        close(serverSocket);
        throw runtime_error("Error al enlazar el socket");
    }

    //Escucha para las conexiones entrantes
    if(listen(serverSocket, 64) < 0){
        close(serverSocket);
        throw runtime_error("Error al escuchar con el socket");
    }
}

/*
    Implementación del destructor
    Cierra el servidor asegurandose de que
    los clientes terminaron de ejecutarse
*/
Server::~Server(){
    close(serverSocket);
    for(auto& thr : clientsThreads){
        if(thr.joinable())
            thr.join();
    }
}

/*
    Implementación de start
    Inicializa el servidor
*/
void Server::start(){
    cout << "Se inicializó el servidor en el puerto: " << port << endl;
    while(true){
        int newSocket = accept(serverSocket, nullptr, nullptr);
        if(newSocket < 0){
            continue;
        }

        char nameBuffer[256];
        int bytesRead = read(newSocket, nameBuffer, sizeof(nameBuffer) - 1);
        if (bytesRead <= 0) {
            close(newSocket);
            continue;
        }
        nameBuffer[bytesRead] = '\0';

        //Recibe el username del cliente y le asigna un hilo de ejecución
        string clientName(nameBuffer);
        ClientInfo clientInfo{newSocket, clientName, ClientInfo::Status::ACTIVE};
        clientsThreads.emplace_back(&Server::clientHandle, this, clientInfo);
    }
}

/*
    Implementación del clientHandle
    Maneja la solicitud del cliente
*/
void Server::clientHandle(const ClientInfo& clientInfo){
    char buffer[512];
    int bytesRead;

    {
        lock_guard<mutex> lock(mtx);
        clientSockets.push_back(clientInfo.socket);
    }

    //Lee la entrada del usuario y la prepara para enviarla a los demás clientes
    while((bytesRead = read(clientInfo.socket, buffer, sizeof(buffer) - 1)) > 0){
        buffer[bytesRead] = '\0';
        string message = buffer;
        broadcastMessage(message, clientInfo.socket);
    }

    {
        lock_guard<mutex> lock(mtx);
        auto it = find(clientSockets.begin(), clientSockets.end(), clientInfo.socket);
        if(it != clientSockets.end()){
            clientSockets.erase(it);
        }
    }

    close(clientInfo.socket);
}
/*
    Implementación de broadcastMessage
    Para envíar un mensaje a todos los clientes exceptuando al remitente
*/
void Server::broadcastMessage(const string& message, int senderSocket){
    lock_guard<mutex> lock(mtx);
    for (int socket : clientSockets) {
        if (socket != senderSocket) {
            send(socket, message.c_str(), message.size(), 0);
        }
    }
}