/* *
 * Cabecera de JsonMaker, para crear JSON para envíar a los clientes.
 */

#ifndef JSONMAKER_H
#define JSONMAKER_H

#include "ClientInfo.h"

#include <string>
#include <memory>
#include <unordered_map>
#include "../../lib/json.hpp"

using namespace std;
using json = nlohmann::json;

class JsonMaker {
    private:
        static json responseNoUser(string operation, string username);
        static json responseNoRoom(string operation, string roomname);
        static json reponseNotJoined(string operation, string roomname);
    
    public:
        static json makeInvalid();

        static json makeIdentifySuccess(string username);
        static json makeIdentifyUserExists(string username);
        static json makeIdentifyAdvice(string username);

        static json makeStatusAdvice(string username, string status);

        static json makeUsersConnected(unordered_map<string, string> users_connected);

        static json makeTextFrom(string username, string text);
        static json makeTextNoUser(string username);

        static json makePublicText(string username, string text);

        static json makeRoomSuccess(string roomname);
        static json makeRoomExists(string roomname);

        static json makeInvitation(string username, string roomname);
        static json makeInviteNoRoom(string roomname);
        static json makeInviteNoUser(string username);

        static json makeJoinSuccess(string roomname);
        static json makeJoinedRoom(string roomname, string username);
        static json makeJoinNoRoom(string roomname);
        static json makeJoinNotInvited(string roomname);

        static json makeRoomUsers(string roomname, unordered_map<string, string> users_in_room);
        static json makeUsersNoRoom(string roomname);
        static json makeRoomUsersNotJoined(string roomname);

        static json makeRoomTextFrom(string roomname, string username, string text);
        static json makeNoRoomTextFrom(string roomname);
        static json makeRoomTextNotJoined(string roomname);

        static json makeLeftAdvice(string roomname, string username);
        static json makeNoRoomLeft(string roomname);
        static json makeRoomLeftNotJoined(string roomname);

        static json makeDisconnectAdvice(string username);
};

#endif