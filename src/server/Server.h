/*
    Header de la clase servidor
    Se definen atributos y comportamientos del servidor
*/
#ifndef SERVER_H
#define SERVER_H


#include <thread> //Permite hilos
#include <vector> //Estructura dinámica para los clientes
#include <sys/socket.h> //Operaciones básicas con sockets
#include <netinet/in.h> //Estructura sockaddr_in

using namespace std;

class Server{
    private:
        int port;
        int sFd;
        int addrLen;
        struct sockaddr_in address;
        vector<thread> clients;

    /*
        Estos métodos son privados dado que el servidor 
        será el único que los utilice internamente.
    */
        void setupSocket();
        void acceptClients();
        void handleClient(int clientSocket);

    public:
    //Constructor, destructor y metodo de inicialización
        Server(int port);
        ~Server();

        void start();
}

#endif