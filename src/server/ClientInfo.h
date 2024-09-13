/* *
 * Cabecera de ClientInfo, para acceder al estado del cliente.
 */

#ifndef CLIENTINFO_H
#define CLIENTINFO_H

#include "Status.h"
#include <iostream>
#include <string>
#include <unistd.h>
#include <algorithm>
#include <vector>

using namespace std;

class ClientInfo {
    private:
        int socket;
        string username;
        Status status;
        vector<string> user_rooms;
        vector<string> invitations;

    public:
        ClientInfo(int _socket, string _username, Status _status);
        ~ClientInfo();
    
        int getSocket();
        string getUsername();
        Status getStatus();
        vector<string> getUserRooms();
    
        void setSocket(int _socket);
        void setUsername(string _username);
        void setStatus(string new_status);
    
        string statusToString();
        void closeSocket();
        void joinRoom(string roomname);
        void exitRoom(string roomname);

        void invite(string roomname);
        void invitationExpire(string roomname);
        bool isInvited(string roomname);
};

#endif