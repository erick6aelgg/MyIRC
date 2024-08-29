/*
    Encabezado del cliente
    Se declaran atributos y comportamiento
*/

#include <iostream>
#include <string>
#include <thread>
#include <cstring>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <mutex>

using namespace std;

class Client {
    private:
        string serverIp;
        int serverPort;
        int clientSocket;
        string usrname;
        mutex mtx;

    public:
        Client(const string& serverIp, int serverPort);
        ~Client();
        int getClientSocket();

        void connectToServer();
        void sendMessage(const string& message);
        void receiveMessages();
        void handleUserInput();
};