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

    //Añade al cliente a los clientes registrados en el servidor
    {
        lock_guard<mutex> lock(mtx);
        clientsInfos.push_back(clientInfo);
    }

    //Interacción de un cliente con el resto 
    while((bytesRead = read(clientInfo.socket, buffer, sizeof(buffer) - 1)) > 0){
        buffer[bytesRead] = '\0';
        string message = buffer;
        broadcastMessage(message, clientInfo);
    }

    //Quita al cliente de los clientes registrados 
    {
        lock_guard<mutex> lock(mtx);
        auto it = find(clientsInfos.begin(), clientsInfos.end(), clientInfo);
        if(it != clientsInfos.end()){
            clientsInfos.erase(it);
        }
    }

    //Desconecta el socket del cliente
    close(clientInfo.socket);
}

/*
    Implementación de sendClient
    Para enviar mensaje a un cliente en especifico
 */
void Server::sendClient(const string& message, const ClientInfo& clientInfo){
    lock_guard<mutex> lock(mtx);
    send(clientInfo.socket, message.c_str(), message.size(), 0);
}

/*
    Implementación de broadcastMessage
    Para envíar un mensaje a todos los clientes exceptuando al remitente
*/
void Server::broadcastMessage(const string& message, const ClientInfo& clientInfo){
    lock_guard<mutex> lock(mtx);
    for (ClientInfo ci : clientsInfos) {
        if (clientInfo != ci) {
            send(ci.socket, message.c_str(), message.size(), 0);
        }
    }
}


/*
    Implementación de handlejson
    
*/
void Server::handleJson(const string& message, ClientInfo& clientInfo){
    try{
        json jason = json::parse(message);
        string type = jason["type"];
        if(type == "IDENTIFY"){
            handleIdentify(jason, clientInfo);
        }else if(type == "STATUS"){
            //Falta implementar
        }else if(type == "USERS"){
            //Falta implementar
        }else if(type == "TEXT"){
            //Falta implementar
        }else if(type == "PUBLIC_TEXT"){
            //Falta implementar
        }else if(type == "NEW_ROOM"){
            //Falta implementar
        }else if(type == "INVITE"){
            //Falta implementar
        }else if(type == "JOIN_ROOM"){
            //Falta implementar
        }else if(type == "ROOM_TEXT"){
            //Falta implementar
        }else if(type == "LEAVE_ROOM"){
            //Falta implementar
        }else if(type == "DISCONNECT"){
            //Falta implementar
        }
    }catch(const json::exception& e){
        json notDefined;
        notDefined["type"] = "RESPONSE";
        notDefined["operation"] = "INVALID";
        notDefined["result"] = "INVALID";
        sendClient(notDefined.dump(), clientInfo);
    }
}

/*
    Implementación de handleIdentify
    Genera mensajes para responder a la solicitud de identificación
*/
void Server::handleIdentify(const json& jason, ClientInfo& clientInfo){
    string username = jason["username"];
    string message;
    {
        lock_guard<mutex> losck(mtx);
        for(ClientInfo ci : clientsInfos){
            if(ci.userName == username){
                json exists;
                exists["type"] = "RESPONSE";
                exists["operation"] = "IDENTIFY";
                exists["result"] = "USER_ALREADY_EXISTS";
                exists["extra"] = username;
                
                sendClient(exists.dump(), clientInfo);
                return;
            }
        }
        clientInfo.userName = username;
        json succes;
        succes["type"] = "RESPONSE";
        succes["operation"] = "IDENTIFY";
        succes["result"] = "USER_ALREADY_succes";
        succes["extra"] = clientInfo.userName;
        message = succes.dump();
        sendClient(message, clientInfo);

        json newUser;
        newUser["type"] = "NEW_USER";
        newUser["username"] = clientInfo.userName;
        broadcastMessage(newUser.dump(), clientInfo);
    }
}