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
#include <string>
#include <memory>
#include <mutex>
#include <unistd.h>
#include <algorithm>

using namespace std;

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
};

//Clase servidor
class Server{
    private:
        int port;
        int serverSocket;
        mutex mtx;
        struct sockaddr_in serverAddress;
        vector<int> clientSockets;
        vector<thread> clientsThreads;

    /*
        Estos métodos son privados dado que el servidor 
        será el único que los utilice internamente.
    */  
        void clientHandle(const ClientInfo& clientInfo);
        void broadcastMessage(const string& message, int senderSocket);

    public:
    //Constructor, destructor y metodo de inicialización
        Server(int port);
        ~Server();

        void start();
}; 
#endif