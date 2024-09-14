/*
    Header de la clase servidor
    Se definen atributos y comportamientos del servidor
    Permite la conexión entre diversos clientes
*/
#ifndef SERVER_H
#define SERVER_H

#include "Status.h"
#include "ClientInfo.h"
#include "Room.cpp"
#include "JsonMaker.cpp"

#include <thread> //Permite hilos
#include <unordered_map> //Estructura de datos para los clientes.
#include <sys/socket.h> //Operaciones básicas con sockets.
#include <netinet/in.h> //Estructura sockaddr_in para los sockets.
#include <arpa/inet.h> //Manejo de direcciones ip.
#include <string> //Para manejar cadenas.
#include <memory> //Para el puntero inteligente shared_ptr.
#include <unistd.h> //Manejo de procesos del SO como read().
#include "../../lib/json.hpp" //Para el manejo de Json.

using namespace std;
using json = nlohmann::json;

//Clase servidor
class Server {
    private:
        int server_socket;
        string ip_address;
        int port;
        struct sockaddr_in server_address;
        unordered_map<string, shared_ptr<ClientInfo>> clients_infos;
        unordered_map<string, shared_ptr<Room> > rooms;
        vector<thread> clients_threads;

    /* *
     * Estos métodos son privados dado que el servidor 
     * será el único que los utilice internamente.
     */  
        void handleClient(shared_ptr<ClientInfo> client_info);
        void disconnect(shared_ptr<ClientInfo> client_info);
        void sendToClient(const shared_ptr<ClientInfo> client_info, const string& message);
        void broadcastMessage(const shared_ptr<ClientInfo> client_info, const string& message);
        void roomMessage(const shared_ptr<ClientInfo> client_info, const string& message, const string roomname);
        void handleJson(const string& message, shared_ptr<ClientInfo> client_info);
        bool userExists(string username);
        bool roomExists(string roomname);

        void sendInvalid(shared_ptr<ClientInfo> client_info);
        void handleIdentify(const json& recived_json, shared_ptr<ClientInfo> client_info);
        void handleStatus(const json& recived_json, shared_ptr<ClientInfo> client_info);
        bool validStatus(string status);
        void handleUsers(const shared_ptr<ClientInfo> client_info);
        void handleText(const json& recived_json, const shared_ptr<ClientInfo> client_info);
        void handlePublicText(const json& recived_json, const shared_ptr<ClientInfo> client_info);
        void handleNewRoom(const json& recived_json, shared_ptr<ClientInfo> client_info);
        void handleInvite(const json& recived_json, shared_ptr<ClientInfo> client_info);
        void handleJoinRoom(const json& recived_json, shared_ptr<ClientInfo> client_info);
        void handleRoomUsers(const json& recived_json, shared_ptr<ClientInfo> client_info);
        void handleRoomText(const json& recived_json,const shared_ptr<ClientInfo> client_info);
        void handleLeftRoom(const json& recived_json, shared_ptr<ClientInfo> client_info);
        void userLeftRoom(string roomname, shared_ptr<Room> room, shared_ptr<ClientInfo> client_info);
        void handleDisconnect(shared_ptr<ClientInfo> client_info);

    public:
    //Constructor, destructor y metodo de inicialización
        Server(string _ip_address, int _port);
        ~Server();

        void start();
}; 
#endif
