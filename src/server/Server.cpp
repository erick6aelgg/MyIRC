/*
    Clase Server
    Implementa los métodos del header "Server.h"
*/

#include "Server.h" //Header del servidor
#include <unistd.h> //Manejo de sockets
#include <stdexcept> //Manejo de excepciones standard
#include <iostream> //Entrada y salida en terminal

using namespace std;

/*
    Implementación del constructor.
    Se recibe un entero que tomará el valor del puerto.
    Se toma el espacio que utilizaremos para la dirección Ip.
*/
Server::Server(string ipAddress, int port) : ipAddress(ipAddress), port(port){
    //Crea el socket
    serverSocket = socket(AF_INET6, SOCK_STREAM, 0);
    if(serverSocket < 0)
        throw runtime_error("Error al crear el socket");
    

    // Permitir que el socket acepte conexiones IPv4 e IPv6
    int option = 0;
    if (setsockopt(serverSocket, IPPROTO_IPV6, IPV6_V6ONLY, &option, sizeof(option)) < 0) {
        close(serverSocket);
        throw runtime_error("Error al aceptar conexiones tanto IPv4 como IPv6");
    }
    
    memset(&serverAddress, 0, sizeof(serverAddress));
    serverAddress.sin6_family = AF_INET6;
    serverAddress.sin6_port = htons(port);

    //Se convierte la dirección IP en IPv6
    if(inet_pton(AF_INET6, ipAddress.c_str(), &serverAddress.sin6_addr) <= 0)
        throw runtime_error("La dirección IP no es válida");
    

    //Asocia el socket al puerto
    if(bind(serverSocket, (struct sockaddr*)&serverAddress, sizeof(serverAddress)) < 0){
        close(serverSocket);
        throw runtime_error("Error al enlazar el socket");
    }

    //Escucha para las conexiones entrantes.
    //Permite escuchar el máximo de clientes como el dispositivo soporte.
    if(listen(serverSocket, SOMAXCONN) < 0){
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
    cout << "Se inicializó el servidor" << endl << "Puerto: " << port << endl << "Ip: " << ipAddress << endl;
    
    while(true){
        int newSocket = accept(serverSocket, nullptr, nullptr);
        if(newSocket < 0)
            continue;
        
        auto clientInfo = make_shared<ClientInfo>(newSocket, "", ClientInfo::Status::ACTIVE);

        //cout << "Cliente en hilo" << endl;
        clientsThreads.emplace_back(&Server::handleClient, this, clientInfo);
    }
}

/*
    Implementación del clientHandle
    Maneja la solicitud del cliente
*/
void Server::handleClient(shared_ptr<ClientInfo> clientInfo){
    char buffer[512];
    int bytesRead;

    //Añade al cliente a los clientes registrados en el servidor
    {
        lock_guard<mutex> lock(mtx);
        clientsInfos[clientInfo->socket] = clientInfo;
    }

    //Interacción de un cliente con el resto 
    while((bytesRead = read(clientInfo->socket, buffer, sizeof(buffer) - 1)) > 0){
        buffer[bytesRead] = '\0';
        string message(buffer);

        handleJson(message, clientInfo);
        if(clientInfo->userName.empty())
            break;
    }

    //Quita al cliente de los clientes registrados 
    {
        lock_guard<mutex> lock(mtx);
        auto client = clientsInfos.find(clientInfo->socket);

        if(client != clientsInfos.end()){
            clientsInfos.erase(client);
        }
    }

    //Desconecta el socket del cliente
    if(clientInfo->socket != -1)
        close(clientInfo->socket);
}

/*
    Implementación de sendClient
    Para enviar mensaje a un cliente en especifico
 */
void Server::sendClient(const string& message, const shared_ptr<ClientInfo> clientInfo){
    //lock_guard<mutex> lock(mtx);
    //string m = message + '\0';
    send(clientInfo->socket, message.c_str(), message.size(), 0);
}

/*
    Implementación de broadcastMessage
    Para envíar un mensaje a todos los clientes exceptuando al remitente
*/
void Server::broadcastMessage(const string& message, const shared_ptr<ClientInfo> clientInfo){
    //lock_guard<mutex> lock(mtx);
    for (const auto& [socket, ci] : clientsInfos) {
        if (ci->socket != clientInfo->socket) {
            send(ci->socket, message.c_str(), message.size(), 0);
        }
    }
}

/*
    Implementación de handlejson
    Para leer el json recibido y generar una respuesta de ser necesario
*/
void Server::handleJson(const string& message, shared_ptr<ClientInfo> clientInfo){    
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
            handlePublicText(jason, clientInfo);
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
            //Falta implementar caso "LEFT_ROOM"
            handleDisconnect(clientInfo);
        }else{
            notDefinedJson(clientInfo);
        }
    }catch(const json::exception& e){
        notDefinedJson(clientInfo);
    }
}

void Server::notDefinedJson(shared_ptr<ClientInfo> clientInfo){
        json notDefined;
        notDefined["type"] = "RESPONSE";
        notDefined["operation"] = "INVALID";
        notDefined["result"] = "INVALID";
        sendClient(notDefined.dump(), clientInfo);
        clientInfo->userName = "";
}

/*
    Implementación de handleIdentify
    Genera mensajes para responder a la solicitud de identificación
*/
void Server::handleIdentify(const json& jason, shared_ptr<ClientInfo> clientInfo){    
    string username = jason["username"];
    if(username.empty() || username.length() >= 8){
        notDefinedJson(clientInfo);
        return;
    }

    string message;
    {
        //Verifica que el username sea único
        lock_guard<mutex> losck(mtx);
        for(auto& [socket, ci] : clientsInfos){
            if(ci->userName == username){
                json exists;
                exists["type"] = "RESPONSE";
                exists["operation"] = "IDENTIFY";
                exists["result"] = "USER_ALREADY_EXISTS";
                exists["extra"] = username;

                sendClient(exists.dump(), clientInfo);
                return;
            }
        }
        //Asigna el username al cliente que lo envió
        clientInfo->userName = username;

        //Crea el mensaje de respuesta
        json success;
        success["type"] = "RESPONSE";
        success["operation"] = "IDENTIFY";
        success["result"] = "SUCCESS";
        success["extra"] = clientInfo->userName;
        message = success.dump();
        sendClient(message, clientInfo);

        //Notifica a otros clientes sobre el nuevo usuario
        json newUser;
        newUser["type"] = "NEW_USER";
        newUser["username"] = clientInfo->userName;
        broadcastMessage(newUser.dump(), clientInfo);
    }
}

/*
    Implementación de handlePublicText
    Maneja la llegada de un mensaje
*/
void Server::handlePublicText(const json& jason, const shared_ptr<ClientInfo> clientInfo){
    //Crea el json para el mensaje
    json pTFrom;
    pTFrom["type"] = "PUBLIC_TEXT_FROM";
    pTFrom["username"] = clientInfo->userName;
    pTFrom["text"] = jason["text"];

    //Envía el json
    broadcastMessage(pTFrom.dump(), clientInfo);
}

/*
    Implementación de handleDisconnect
    Para notificar la desconexión al cliente
*/
void Server::handleDisconnect(shared_ptr<ClientInfo> clientInfo){
    //Prepara el mensaje de la desconexión
    json disconnect;
    disconnect["type"] = "DISCONNECTED";
    disconnect["username"] = clientInfo->userName;
    broadcastMessage(disconnect.dump(), clientInfo);
    clientInfo->userName = "";
}