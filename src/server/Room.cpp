/* *
 * Implementaciones de los métodos de "Room.h"
 */

#include "Room.h"

using namespace std;

Room::Room(shared_ptr<ClientInfo> client_info) {
    users_in_room[client_info->getUsername()] = client_info;
    number_of_users = 1;
}

Room::~Room(){}

int Room::getNumberOfUsers() {
    return number_of_users;
}

void Room::addUser(shared_ptr<ClientInfo> client_info) {
    users_in_room[client_info->getUsername()] = client_info;
    number_of_users++;
}

void Room::eraseUser(shared_ptr<ClientInfo> client_info){
    users_in_room.erase(client_info->getUsername());
    number_of_users--;
}

bool Room::searchUser(shared_ptr<ClientInfo> client_info) {
    auto it = users_in_room.find(client_info->getUsername());
    if(it != users_in_room.end())
        return true;
    return false;
}

unordered_map<string, shared_ptr<ClientInfo>> Room::clientsInRoom(){
    return users_in_room;
}

unordered_map<string, string> Room::usersInRoom(){
    unordered_map<string, string> users_status;
    for(auto& [username, ci] : users_in_room)
        users_status[username] = ci->statusToString();

    return users_status;
}