/* *
 * Cabecera de ClientInfo, para acceder al estado del cliente.
 */

#ifndef CLIENTINFO_H
#define CLIENTINFO_H

#include "Status.h"
#include <iostream>
#include <string>
#include <unistd.h>

using namespace std;

class ClientInfo {
    private:
        int socket;
        string username;
        Status status;

    public:
        ClientInfo(int _socket, string _username, Status _status);
        ~ClientInfo();
    
        int getSocket();
        string getUsername();
        Status getStatus();
    
        void setSocket(int _socket);
        void setUsername(string _username);
        void stringToStatus(string new_status);
    
        string statusToString();
        void closeSocket();
};

#endif