/* * 
 * Clase Server
 * Implementa los métodos del header "Server.h"
 */

#include "Server.h" //Header del servidor
#include <unistd.h> //Manejo de sockets
#include <stdexcept> //Manejo de excepciones standard
#include <iostream> //Entrada y salida en terminal

using namespace std;

/* *
 * Implementación del constructor.
 * Se recibe un string que tomará el valor de la dirección Ip.
 * Se recibe un int que tomará el valor del puerto.
 */
Server::Server(string _ip_address, int _port) : ip_address(_ip_address), port(_port) {
    //Crea el socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if(server_socket < 0)
        throw runtime_error("Error al crear el socket");
    
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr=inet_addr(ip_address.c_str());
    server_address.sin_port = htons(port);
    
    //Asocia el socket al puerto
    if(::bind(server_socket, (struct sockaddr*)&server_address, sizeof(server_address)) < 0) {
        close(server_socket);
        throw runtime_error("Error al enlazar el socket");
    }

    //Escucha para las conexiones entrantes.
    //Permite escuchar el máximo de clientes como el dispositivo soporte.
    if(listen(server_socket, SOMAXCONN) < 0) {
        close(server_socket);
        throw runtime_error("Error al escuchar con el socket");
    }
}

/* *
 * Implementación del destructor.
 * Cierra el servidor asegurandose de que
 * los clientes terminaron de ejecutarse.
 */
Server::~Server() {
    close(server_socket);
    for(auto& thr : clients_threads) {
        if(thr.joinable())
            thr.join();
    }
}

/* *
 * Implementación de start.
 * Inicializa el servidor.
 */
void Server::start(){
    cout << "Se inicializó el servidor" << endl << "Dirección Ip: " << ip_address << endl << "Puerto: " << port << endl;
    
    while(true) {
        int new_socket = accept(server_socket, nullptr, nullptr);
        if(new_socket < 0)
            continue;
        
        auto client_info = make_shared<ClientInfo>(new_socket, "", Status::ACTIVE);
        clients_threads.emplace_back(&Server::handleClient, this, client_info);
    }
}

/* *
 * Implementación del clientHandle.
 * Maneja la solicitud del cliente.
 */
void Server::handleClient(shared_ptr<ClientInfo> client_info) {
    char buffer[1024];
    int bytesRead;
    
    //Interacción de un cliente con el resto 
    while((bytesRead = read(client_info->getSocket(), buffer, sizeof(buffer) - 1)) > 0) {
        buffer[bytesRead] = '\0';
        string message(buffer);
        handleJson(message, client_info);
        if(client_info->getSocket() == -1)
            break;
    }
    
    if(client_info->getSocket() != -1)
        disconnect(client_info);
}

/* *
 * Implementación del método disconnect.
 * Elimina al usuario de los registros.
 */
void Server::disconnect(shared_ptr<ClientInfo> client_info) {
    //Quita al cliente de los clientes registrados.
    auto it = clients_infos.find(client_info->getUsername());
    if(it != clients_infos.end())
        clients_infos.erase(it); 
    
    //Lo elimina de todos los cuartos en los que se encontraba.
    for(string roomname : client_info->getUserRooms()){
        auto it = rooms.find(roomname);
        if(it != rooms.end()){
            userLeftRoom(roomname, it->second, client_info);
        }
    }

    //Desconecta el socket del cliente.
    if(client_info->getSocket() != -1)
        client_info->closeSocket();
}

/* *
 * Implementación de sendToClient.
 * Para enviar mensaje a un cliente en especifico.
 */
void Server::sendToClient(const shared_ptr<ClientInfo> client_info, const string& message){
    send(client_info->getSocket(), message.c_str(), message.size(), 0);
}

/* *
 * Implementación de broadcastMessage.
 * Para envíar un mensaje a todos los clientes exceptuando al remitente y a usuarios no identificados.
 */
void Server::broadcastMessage(const shared_ptr<ClientInfo> client_info, const string& message){
    for (const auto& [username, ci] : clients_infos) {
        if (ci->getSocket() != client_info->getSocket() && !(client_info->getUsername().empty())) {
            send(ci->getSocket(), message.c_str(), message.size(), 0);
        }
    }
}

/* *
 * Implementación de roomMessage.
 * Para envíar un mensaje a todos los clientes de un cuarto exceptuando al remitente.
 */
void Server::roomMessage(const shared_ptr<ClientInfo> client_info, const string& message, const string roomname){
    auto it = rooms.find(roomname);
    for (const auto& [username, ci] : it->second->clientsInRoom()) {
        if (ci->getSocket() != client_info->getSocket() && !(client_info->getUsername().empty())) {
            send(ci->getSocket(), message.c_str(), message.size(), 0);
        }
    }
}

/* *
 * Implementación de userExists.
 * Para envíar saber si el usuario existe.
 */
bool Server::userExists(string username){
    auto it = clients_infos.find(username);
    return it != clients_infos.end();
}

/* *
 * Implementación de roomExists.
 * Para envíar saber si el cuarto existe.
 */
bool Server::roomExists(string roomname) {
    auto it = rooms.find(roomname);
    return it != rooms.end();
}

/* *
 * Implementación de handlejson
 * Para leer el json recibido y generar una respuesta de ser necesario
 */

void Server::handleJson(const string& message, shared_ptr<ClientInfo> client_info) {    
    try{
        json recived_json = json::parse(message);
        cout << recived_json.dump() << endl; 
        string type = recived_json["type"];
        if(type == "IDENTIFY") {
            handleIdentify(recived_json, client_info);
        } else if(type == "STATUS") {
            handleStatus(recived_json, client_info);
        } else if(type == "USERS") {
            handleUsers(client_info);
        } else if(type == "TEXT") {
            handleText(recived_json, client_info);
        } else if(type == "PUBLIC_TEXT") {
            handlePublicText(recived_json, client_info);
        } else if(type == "NEW_ROOM") {
            handleNewRoom(recived_json, client_info);
        } else if(type == "INVITE") {
            handleInvite(recived_json, client_info);
        } else if(type == "JOIN_ROOM") {
            handleJoinRoom(recived_json, client_info);
        }else if(type == "ROOM_USERS") {
            handleRoomUsers(recived_json, client_info);
        } else if(type == "ROOM_TEXT") {
            handleRoomText(recived_json, client_info);
        } else if(type == "LEAVE_ROOM") {
            handleLeftRoom(recived_json, client_info);
        } else if(type == "DISCONNECT") {
            handleDisconnect(client_info);
        } else {
            sendInvalid(client_info); 
        }
    } catch(const json::exception& e) {
        sendInvalid(client_info);
    }
}

/* ------------------------------ Send Invalid ------------------------------ */

/* *
 * Implementación de sendInvalid.
 * Para mandar un mensaje de Json inválido al cliente.
 */
void Server::sendInvalid(shared_ptr<ClientInfo> client_info) {
        json invalid = JsonMaker::makeInvalid();
        sendToClient(client_info, invalid.dump());
        disconnect(client_info);
}

/* ------------------------------ Identify ------------------------------ */
/* *
 * Implementación de handleIdentify.
 * Para validar la solicitud de identificación.
 */
void Server::handleIdentify(const json& recived_json, shared_ptr<ClientInfo> client_info) {
    string username = recived_json["username"];

    if(username.empty() || username.length() > 8){
        sendInvalid(client_info);
        return;
    }

    json IdentifyResult;

    if(userExists(username)){
        IdentifyResult = JsonMaker::makeIdentifyUserExists(username);
        sendToClient(client_info, IdentifyResult.dump());
        client_info->closeSocket();
        return;
    }

    client_info->setUsername(username);
    IdentifyResult = JsonMaker::makeIdentifySuccess(username);
    sendToClient(client_info, IdentifyResult.dump());

    clients_infos[client_info->getUsername()] = client_info;

    broadcastMessage(client_info, JsonMaker::makeIdentifyAdvice(username).dump());
}

/* ------------------------------ Status ------------------------------ */

/* *
 * Implementación de handleStatus.
 * Maneja la llegada de una solicitud de cambio de estado.
 */
void Server::handleStatus(const json& recived_json, shared_ptr<ClientInfo> client_info) {
    string status = recived_json["status"];
        cout << status << endl;

    if(!validStatus(status)){
        cout << "invalid status" << endl;
        sendInvalid(client_info);
        return;
    }
    if(!validStatus(client_info->statusToString())){
        cout << client_info->statusToString() << endl;
        sendInvalid(client_info);
        return;
    }

    if(status == client_info->statusToString())
        return;

    client_info->setStatus(status);
    json statusResult = JsonMaker::makeStatusAdvice(client_info->getUsername(), status);
    broadcastMessage(client_info, statusResult.dump());
}

bool Server::validStatus(string status) {
    return (status == "ACTIVE" || status == "AWAY" || status == "BUSY" );
}
/* ------------------------------ Users ------------------------------ */

/* *
 * Implementación de handleUsers.
 * Maneja la llegada de una solicitud para mostrar a los usuarios conectados.
 */
void Server::handleUsers(const shared_ptr<ClientInfo> client_info) {
    unordered_map<string, string> users_connected;
    for(auto& [userName, ci] : clients_infos)
        users_connected[userName] = ci->statusToString();
    json users = JsonMaker::makeUsersConnected(users_connected);
    sendToClient(client_info, users.dump());
}

/* ------------------------------ Text ------------------------------ */

/* *
 * Implementación de handleText.
 * Maneja la llegada de una solicitud de mensaje privado.
 */
void Server::handleText(const json& recived_json, const shared_ptr<ClientInfo> client_info) {
    json text;
    auto it = clients_infos.find(recived_json["username"]);
    if(it != clients_infos.end()){
        text = JsonMaker::makeTextFrom(client_info->getUsername(), recived_json["text"]);
        sendToClient(it->second, text.dump());
    }else{
        text = JsonMaker::makeTextNoUser(recived_json["username"]);
        sendToClient(client_info, text.dump());
    }    
}

/* ------------------------------ Public text ------------------------------ */

/* *
 * Implementación de handlePublicText.
 * Maneja la llegada de un mensaje público.
 */
void Server::handlePublicText(const json& recived_json, const shared_ptr<ClientInfo> client_info) {
    json public_text = JsonMaker::makePublicText(client_info->getUsername(), recived_json["text"]);
    broadcastMessage(client_info, public_text.dump());
}

/* ------------------------------ New Room ------------------------------ */

/* *
 * Implementación de handleNewRoom.
 * Maneja la petición de crear un cuarto.
 */
void Server::handleNewRoom(const json& recived_json, shared_ptr<ClientInfo> client_info) {
    json room_response;
    string roomname = recived_json["roomname"];
    if(roomname.empty() || roomname.length() > 16){
        sendInvalid(client_info);
        return;
    }
    
    if(!roomExists(roomname)){
        rooms[roomname] = make_shared<Room>(client_info);
        room_response = JsonMaker::makeRoomSuccess(roomname);
        client_info->joinRoom(roomname);
    }else{
        room_response = JsonMaker::makeRoomExists(roomname);
    }

    sendToClient(client_info, room_response.dump());
}

/* ------------------------------ Invite ------------------------------ */

/* *
 * Implementación de handleInvite.
 * Maneja la petición de invitar otros usuarios a un cuarto.
 */
void Server::handleInvite(const json& recived_json, const shared_ptr<ClientInfo> client_info) {
    json invite_result; 
    string roomname = recived_json["roomname"];
    vector<string> usernames = recived_json["usernames"].get<vector<string>>();
    
    
    if(!roomExists(roomname)){
        invite_result = JsonMaker::makeInviteNoRoom(roomname);
        sendToClient(client_info, invite_result.dump());
        return;
    }
        
    for(string username : usernames) {
        if(!userExists(username)){
            invite_result = JsonMaker::makeInviteNoUser(username);
            sendToClient(client_info, invite_result.dump());
            return;
        }
    }

    invite_result = JsonMaker::makeInvitation(client_info->getUsername(), roomname);
    for(string username : usernames){
        auto ite = clients_infos.find(username);
        sendToClient(ite->second, invite_result.dump());
        ite->second->invite(roomname);
    }
}

/* ------------------------------ Join Room ------------------------------ */

/* *
 * Implementación de handleJoinRoom.
 * Maneja la petición de unirse a un cuarto.
 */
void Server::handleJoinRoom(const json& recived_json, shared_ptr<ClientInfo> client_info) {
    string roomname = recived_json["roomname"];
    json join_result;
    auto it = rooms.find(roomname);
    if(it != rooms.end() && client_info->isInvited(roomname)) {
        join_result = JsonMaker::makeJoinSuccess(roomname);
        it->second->addUser(client_info);
        client_info->invitationExpire(roomname);
        roomMessage(client_info, JsonMaker::makeJoinedRoom(roomname, client_info->getUsername()).dump(), roomname);
    } else if(!roomExists(roomname)) {
        join_result = JsonMaker::makeJoinNoRoom(roomname);
        client_info->invitationExpire(roomname);
    } else {
        join_result = JsonMaker::makeJoinNotInvited(roomname);
    }
    
    sendToClient(client_info, join_result.dump());    
}

/* ------------------------------ Room Users ------------------------------ */

/* *
 * Implementación de handleRoomUsers.
 * Maneja la petición de unirse mostrar los usuarios de un cuarto.
 */
void Server::handleRoomUsers(const json& recived_json,const shared_ptr<ClientInfo> client_info) {
    string roomname = recived_json["roomname"];
    json room_user_result;

    auto it = rooms.find(roomname);
    if(it != rooms.end()){
        if(it->second->searchUser(client_info)){
            room_user_result = JsonMaker::makeRoomUsers(roomname, it->second->usersInRoom());
        }else{
            room_user_result = JsonMaker::makeRoomUsersNotJoined(roomname);
        }
    }else{
        room_user_result = JsonMaker::makeUsersNoRoom(roomname);
    }
        cout << room_user_result.dump() << endl;
    
    sendToClient(client_info, room_user_result.dump());
}

/* ------------------------------ Room text ------------------------------ */

/* *
 * Implementación de handleRoomtext.
 * Maneja la petición de mandar mensajes a los usuarios de un cuarto.
 */
void Server::handleRoomText(const json& recived_json,const shared_ptr<ClientInfo> client_info) {
    string roomname = recived_json["roomname"];
    string text = recived_json["text"];
    json room_text_result;

    auto it = rooms.find(roomname);
    if(it != rooms.end()){
        if(it->second->searchUser(client_info)){
            room_text_result = JsonMaker::makeRoomTextFrom(roomname, client_info->getUsername(), text);
            roomMessage(client_info, room_text_result.dump(), roomname);
        }else{
            room_text_result = JsonMaker::makeRoomTextNotJoined(roomname);
            sendToClient(client_info, room_text_result.dump());
        }
    }else{
        room_text_result = JsonMaker::makeNoRoomTextFrom(roomname);
        sendToClient(client_info, room_text_result.dump());
    }
    
    
}

/* ------------------------------ Left room ------------------------------ */

/* *
 * Implementación de handleLeftRoom.
 * Maneja la petición de salida del usuario de un cuarto.
 */
void Server::handleLeftRoom(const json& recived_json, shared_ptr<ClientInfo> client_info) {
    string roomname = recived_json["roomname"];
    json room_left_result;
    auto it = rooms.find(roomname);
    if(it != rooms.end()){
        if(it->second->searchUser(client_info)){
            userLeftRoom(roomname, it->second, client_info);
        }else{
            room_left_result = JsonMaker::makeRoomLeftNotJoined(roomname);
            sendToClient(client_info, room_left_result.dump());
        }
    }else{
        room_left_result = JsonMaker::makeNoRoomLeft(roomname);
        sendToClient(client_info, room_left_result.dump());
    }
}

void Server::userLeftRoom(string roomname, shared_ptr<Room> room, shared_ptr<ClientInfo> client_info) {
    json room_left_result = JsonMaker::makeLeftAdvice(roomname, client_info->getUsername());
    room->eraseUser(client_info);
    client_info->exitRoom(roomname);
    if(room->getNumberOfUsers() <= 0)
        rooms.erase(roomname);
    else
        roomMessage(client_info, room_left_result.dump(), roomname);
}

/* ------------------------------ Disconnect ------------------------------ */

/* *
 * Implementación de handleDisconnect.
 * Maneja la llegada de una solicitud de desconexión.
 */
void Server::handleDisconnect(shared_ptr<ClientInfo> client_info) {
    json disconnect_json = JsonMaker::makeDisconnectAdvice(client_info->getUsername());
    broadcastMessage(client_info, disconnect_json.dump());
    disconnect(client_info);
}

