/*
    Header de la clase servidor
    Se definen atributos y comportamientos del servidor
*/
#ifndef SERVER_H
#define SERVER_H

#include <string>
#include <thread>
#include <vector>
#include <netinet/in.h>

using namespace std;

class Server{
    private:
        int port;
        int sFd;
        int addrlen;
        vector<thread> cThreads;
        struct sAddr_in adress;
    /*
        Estos métodos son privados dado que el servidor 
        será el único que los utilice internamente.
    */

        void setupSocket();
        void acceptClient();
        void handleClient();

    public:
    //Constructor, destructor y metodo de inicialización
        Server(int port);
        ~Server();

        void start();
}