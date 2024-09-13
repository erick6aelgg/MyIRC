/* *
 * Implementaciones de los métodos de "ClientInfo.h"
 */

#include "ClientInfo.h"

using namespace std;

ClientInfo::ClientInfo(int _socket, string _username, Status _status) : socket(_socket), username(_username), status(_status){};

ClientInfo::~ClientInfo() {
    close(socket);
}

int ClientInfo::getSocket() {
    return socket;
}

string ClientInfo::getUsername() {
    return username;
}

Status ClientInfo::getStatus() {
    return status;
}   

void ClientInfo::setSocket(int _socket) {
    socket = _socket;
}

void ClientInfo::setUsername(string _username) {
    username = _username;
}

void ClientInfo::stringToStatus(string _status) {
    if(_status == "ACTIVE")
        status = Status::ACTIVE;
    else if(_status == "AWAY")
        status = Status::AWAY;
    else if(_status == "BUSY")
        status = Status::BUSY;
    else
        status = Status::UNKNOWN;
};

string ClientInfo::statusToString() {
    switch(status) {
        case Status::ACTIVE: return "ACTIVE";
        case Status::AWAY: return "AWAY";
        case Status::BUSY: return "BUSY";
        default: return "UNKNOWN";
    }
}

void ClientInfo::closeSocket(){
    close(socket);
}
