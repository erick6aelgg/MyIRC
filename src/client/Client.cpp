#include "Client.h"

using namespace std;

Client::Client(const string& serverIp, int serverPort) : serverIp(serverIp), serverPort(serverPort){
    clientSocket = socket(AF_INET, SOCK_STREAM, 0);
    if(clientSocket < 0)
        throw runtime_error("Error al crear el socket");
}

Client::~Client(){
    if(clientSocket >= 0)
        close(clientSocket);
}

int Client::getClientSocket(){
    return clientSocket;
}

void Client::connectToServer(){
    sockaddr_in serverAddress;
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(serverPort);

    if(inet_pton(AF_INET, serverIp.c_str(), &serverAddress.sin_addr) <= 0)
        throw runtime_error("Error en la conversión de la IP");

    if(connect(clientSocket, (sockaddr*)&serverAddress, sizeof(serverAddress)) < 0)
        throw runtime_error("Error al conectar al servidor");

    cout << "Ingrese su nombre de usuario: ";
    getline(cin, usrname);

    if(usrname.empty()){
        throw runtime_error("El nombre no puede estar vacío");
    }

    // Enviar el nombre del cliente al servidor
    sendMessage(usrname);
}

void Client::sendMessage(const string& message) {
    lock_guard<mutex> lock(mtx);
    if (send(clientSocket, message.c_str(), message.size(), 0) < 0) {
        throw runtime_error("Error al enviar el mensaje");
    }
}

void Client::receiveMessages() {
    char buffer[512];
    ssize_t bytesRead;
    while ((bytesRead = recv(clientSocket, buffer, sizeof(buffer) - 1, 0)) > 0) {
        buffer[bytesRead] = '\0';
        lock_guard<mutex> lock(mtx);
        cout << buffer << endl;
        cout << "> ";  // Mostrar el prompt de entrada de nuevo
        cout.flush();  // Asegurar que el prompt se muestra inmediatamente
    }
}

void Client::handleUserInput() {
    string message;
    while (getline(cin, message)) {
        sendMessage(usrname + ": " + message);
    }
}
