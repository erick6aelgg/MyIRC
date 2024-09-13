/* *
 * Cabecera de Room, para el manejo de cuartos.
 */

#ifndef ROOM_H
#define ROOM_H

#include <iostream>
#include <unordered_map> //Estructura de datos para los clientes.
#include <string> //Manejo de cadenas.
#include <memory> //Para el puntero inteligente shared_ptr.
#include "ClientInfo.cpp" //Uso de información de clientes


class Room {
    private:
        int number_of_users;
        unordered_map<string, shared_ptr<ClientInfo>> users_in_room;

    public:
        Room(shared_ptr<ClientInfo> client_info);
        ~Room();

        int getNumberOfUsers();
        void addUser(const shared_ptr<ClientInfo> client_info);
        void eraseUser(const shared_ptr<ClientInfo> client_info);
        bool searchUser(const shared_ptr<ClientInfo> client_info);
        
        unordered_map<string, shared_ptr<ClientInfo>> clientsInRoom();
        unordered_map<string, string> usersInRoom();
};

#endif