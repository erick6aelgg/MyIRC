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
    serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if(serverSocket < 0)
        throw runtime_error("Error al crear el socket");
    
    memset(&serverAddress, 0, sizeof(serverAddress));
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_addr.s_addr=inet_addr(ipAddress.c_str());
    serverAddress.sin_port = htons(port);
    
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
    
    //Interacción de un cliente con el resto 
    while((bytesRead = read(clientInfo->socket, buffer, sizeof(buffer) - 1)) > 0){
        buffer[bytesRead] = '\0';
        string message(buffer);
        handleJson(message, clientInfo);
        if(clientInfo->userName.empty() ||clientInfo->socket == -1)
            break;
    }
    if(clientInfo->socket != -1)
        disconnect(clientInfo);
}

/*
    Implementación del método disconnect.
    Elimina al usuario de los registros
 */
void Server::disconnect(shared_ptr<ClientInfo> clientInfo){
    //Quita al cliente de los clientes registrados 
    auto client = clientsInfos.find(clientInfo->userName);
    
    if(client != clientsInfos.end())
        clientsInfos.erase(client);    

    //Desconecta el socket del cliente
    if(clientInfo->socket != -1)
        close(clientInfo->socket);
}

/*
    Implementación de sendClient
    Para enviar mensaje a un cliente en especifico
 */
void Server::sendClient(const string& message, const shared_ptr<ClientInfo> clientInfo){
    send(clientInfo->socket, message.c_str(), message.size(), 0);
}

/*
    Implementación de broadcastMessage
    Para envíar un mensaje a todos los clientes exceptuando al remitente
*/
void Server::broadcastMessage(const string& message, const shared_ptr<ClientInfo> clientInfo){
    for (const auto& [userName, ci] : clientsInfos) {
        if (ci->socket != clientInfo->socket) {
            send(ci->socket, message.c_str(), message.size(), 0);
        }
    }
}

/* -------------------- Métodos para manejar Json -------------------- */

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
            handleStatus(jason, clientInfo);
        }else if(type == "USERS"){
            handleUsers(clientInfo);
        }else if(type == "TEXT"){
            handleText(jason, clientInfo);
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

/*
    Implementación de handleIdentify
    Genera mensajes para responder a la solicitud de identificación
*/
void Server::handleIdentify(const json& jason, shared_ptr<ClientInfo> clientInfo){    
    string username = jason["username"];
    if(username.empty() || username.length() > 8){
        notDefinedJson(clientInfo);
        return;
    }

    string message;

    {
        //Verifica que el username sea único
        auto it = clientsInfos.find(jason["username"]);
        if(it != clientsInfos.end()){
            json exists;
            exists["type"] = "RESPONSE";
            exists["operation"] = "IDENTIFY";
            exists["result"] = "USER_ALREADY_EXISTS";
            exists["extra"] = username;

            sendClient(exists.dump(), clientInfo);
            return;
        }
        //Asigna el username al cliente que lo envió
        clientInfo->userName = username;

        //Crea el mensaje de respuesta
        json success;
        success["type"] = "RESPONSE";
        success["operation"] = "IDENTIFY";
        success["result"] = "SUCCESS";
        success["extra"] = clientInfo->userName;
        sendClient(success.dump(), clientInfo);

        //Añade al cliente a los clientes registrados en el servidor
    {
        lock_guard<mutex> lock(mtx);
        clientsInfos[clientInfo->userName] = clientInfo;
    }

        //Notifica a otros clientes sobre el nuevo usuario
        json newUser;
        newUser["type"] = "NEW_USER";
        newUser["username"] = clientInfo->userName;
        broadcastMessage(newUser.dump(), clientInfo);
    }
}


/*
    Implementación de handleStatus.
    Maneja la solicitud para cambiar el nombre.
*/
void Server::handleStatus(const json& jason, shared_ptr<ClientInfo> clientInfo){
        string stat = jason["status"];
        if(clientInfo->statusToString() == "UNKNOWN"){
            notDefinedJson(clientInfo);
            return;
        }

        if(stat == clientInfo->statusToString())
            return;
        
        clientInfo->setStatus(stat);

        json newStatus;
        newStatus["type"] = "NEW_STATUS";
        newStatus["username"] = clientInfo->userName;
        newStatus["status"] = stat;
        broadcastMessage(newStatus.dump(), clientInfo);
    }

/*
    Implementación de handleUsers.
    Maneja la solicitud para ver la lista de usuarios.
*/

void Server::handleUsers(const shared_ptr<ClientInfo> clientInfo){
        json userList;
        userList["type"] = "USER_LIST";
        unordered_map<string, string> users;
        for(auto& [userName, ci] : clientsInfos)
            users[userName] = ci->statusToString();
        userList["users"] = users;
        sendClient(userList.dump(4), clientInfo);
    }

/*
    Implementación de handleText.
    Maneja la solicitud para enviar un mensaje privado a otro usuario.
*/
void Server::handleText(const json& jason, const shared_ptr<ClientInfo> clientInfo){
    json txt;
    auto it = clientsInfos.find(jason["username"]);
    if(it != clientsInfos.end()){
        txt["type"] = "TEXT_FROM";
        txt["username"] = clientInfo->userName;
        txt["text"] = jason["text"];
        sendClient(txt.dump(), it->second);
    }else{
        txt["type"] = "RESPONSE";
        txt["operation"] = "TEXT";
        txt["result"] = "NO_SUCH_USER";
        txt["extra"] = jason["username"];
        sendClient(txt.dump(), clientInfo);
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
    json disconnectAdvise;
    disconnectAdvise["type"] = "DISCONNECTED";
    disconnectAdvise["username"] = clientInfo->userName;
    broadcastMessage(disconnectAdvise.dump(), clientInfo);
    disconnect(clientInfo);
}

/*
    Implementación de handleIdentify.
    Genera una respuesta ante un Json no implementado correctamente.
*/
void Server::notDefinedJson(shared_ptr<ClientInfo> clientInfo){
    json notDefined;
    notDefined["type"] = "RESPONSE";
    notDefined["operation"] = "INVALID";
    notDefined["result"] = "INVALID";
    sendClient(notDefined.dump(), clientInfo);
    disconnect(clientInfo);
}