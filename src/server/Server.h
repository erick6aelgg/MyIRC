/*
    Header de la clase servidor
    Se definen atributos y comportamientos del servidor
    Permite la conexión entre diversos clientes
*/
#ifndef SERVER_H
#define SERVER_H

#include <thread> //Permite hilos
#include <vector> //Estructura dinámica para los clientes
#include <sys/socket.h> //Operaciones básicas con sockets
#include <netinet/in.h> //Estructura sockaddr_in
#include <arpa/inet.h> //inet_pton
#include <string>
#include <memory>
#include <mutex>
#include <unistd.h>
#include "../../lib/json.hpp" //Para el manejo de Json

using namespace std;
using json = nlohmann::json;

//Estructura para conocer el socket, username y estado del cliente
struct ClientInfo{
    enum class Status{
        ACTIVE,
        AWAY,
        BUSY
    };
    int socket;
    string userName;
    Status status;
    ClientInfo(int s, const std::string& u, Status st) : socket(s), userName(u), status(st) {}

    bool operator==(const ClientInfo& ci) const {
        return socket == ci.socket;
    }

    bool operator!=(const ClientInfo& ci) const {
        return !(*this == ci);
    }
    
};

//Clase servidor
class Server{
    private:
        int serverSocket;
        string ipAddress;
        int port;
        mutex mtx;
        struct sockaddr_in6 serverAddress;
        vector<ClientInfo> clientsInfos;
        vector<thread> clientsThreads;

    /*
        Estos métodos son privados dado que el servidor 
        será el único que los utilice internamente.
    */  
        void handleClient(shared_ptr<ClientInfo> clientInfo);
        void sendClient(const string& message, const shared_ptr<ClientInfo> clientInfo);
        void broadcastMessage(const string& message, const shared_ptr<ClientInfo> clientInfo);

        void handleJson(const string& message, shared_ptr<ClientInfo> clientInfo);
        void handleIdentify(const json& jason, shared_ptr<ClientInfo> clientInfo);
        void handlePublicText(const json& jason, const shared_ptr<ClientInfo> clientInfo);
        void handleDisconnect(shared_ptr<ClientInfo> clientInfo);

    public:
    //Constructor, destructor y metodo de inicialización
        Server(string ipAddress, int port);
        ~Server();

        void start();
}; 
#endif
