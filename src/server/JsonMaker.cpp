/* *
 * Cabecera de JsonMaker, para crear JSON para envíar a los clientes.
 */

#include "JsonMaker.h"

#include "../../lib/json.hpp"

/* ------------------------------ Auxiliares ------------------------------ */

json JsonMaker::responseNoUser(string operation,string username){
    json no_user;
    no_user["type"] = "RESPONSE";
    no_user["operation"] = operation;
    no_user["result"] = "NO_SUCH_USER";
    no_user["extra"] = username;
    return no_user;
}

json JsonMaker::responseNoRoom(string operation, string roomname){
    json no_room;
    no_room["type"] = "RESPONSE";
    no_room["operation"] = operation;
    no_room["result"] = "NO_SUCH_ROOM";
    no_room["extra"] = roomname;
    return no_room;
}

json JsonMaker::reponseNotJoined(string operation, string roomname){
    json not_joined;
    not_joined["type"] = "RESPONSE";
    not_joined["operation"] = operation;
    not_joined["result"] = "NOT_JOINED";
    not_joined["extra"] = roomname;
    return not_joined;
}

/* ------------------------------ Invalid ------------------------------ */

/* *
 * Implementación de makeInvalid.
 * Regresa un JSON como respuesta ante un Json no implementado correctamente.
 */
json JsonMaker::makeInvalid(){
    json invalid;
    invalid["type"] = "RESPONSE";
    invalid["operation"] = "INVALID";
    invalid["result"] = "INVALID";
    return invalid;
}

/* ------------------------------ Identify ------------------------------ */

/* *
 * Implementación de makeIdentifySuccess.
 * Regresa un JSON para responder a la solicitud de identificación de manera exitosa.
 */
json JsonMaker::makeIdentifySuccess(string username){
    json success;
    success["type"] = "RESPONSE";
    success["operation"] = "IDENTIFY";
    success["result"] = "SUCCESS";
    success["extra"] = username;
    return success;
}

/* *
 * Implementación de makeIdentifyUserExists.
 * Regresa un JSON para responder a la solicitud de identificación 
 * rechazandola dada la existencia de un usuario con el mismo nombre.
 */
json JsonMaker::makeIdentifyUserExists(string username){
    json exists;
    exists["type"] = "RESPONSE";
    exists["operation"] = "IDENTIFY";
    exists["result"] = "USER_ALREADY_EXISTS";
    exists["extra"] = username;
    return exists;
}

/* *
 * Implementación de makeIdentifyAdvice.
 * Regresa un JSON para avisar a los demás usuarios la conexión de uno nuevo.
 */
json JsonMaker::makeIdentifyAdvice(string username){
    json new_user;
    new_user["type"] = "NEW_USER";
    new_user["username"] = username;
    return new_user;
}

/* ------------------------------ Status ------------------------------ */

/* *
 * Implementación de makeIdentifyAdvice.
 * Regresa un JSON para avisar a los demás usuarios el cambio de estado de uno de ellos.
 */
json JsonMaker::makeStatusAdvice(string username, string status) {
        json new_status;
        new_status["type"] = "NEW_STATUS";
        new_status["username"] = username;
        new_status["status"] = status;
        return new_status;
    }

/* ------------------------------ Users ------------------------------ */

/* *
 * Implementación de makeUsersConnected.
 * Regresa un JSON para mostrar los usuarios conectados.
 */
json JsonMaker::makeUsersConnected(unordered_map<string, string> users_connected){
    json users;
    users["type"] = "USER_LIST";
    users["users"] = users_connected;
    return users;
}

/* ------------------------------ Text ------------------------------ */

/* *
 * Implementación de makeTextFrom.
 * Regresa un JSON para enviar de manera un mensaje privada a un usuario.
 */
json JsonMaker::makeTextFrom(string username, string text){
    json text_from;
    text_from["type"] = "TEXT_FROM";
    text_from["username"] = username;
    text_from["text"] = text;
    return text_from;
}

/* *
 * Implementación de makeTextNoUser.
 * Regresa un JSON para notificar que no existe el remitente.
 */
json JsonMaker::makeTextNoUser(string username){
    return JsonMaker::responseNoUser("TEXT", username);
}

/* ------------------------------ Public text ------------------------------ */

/* *
 * Implementación de makePublicText.
 * Regresa un JSON para enviar un mensaje de texto público.
 */
json JsonMaker::makePublicText(string username, string text){
    json public_text;
    public_text["type"] = "PUBLIC_TEXT_FROM";
    public_text["username"] = username;
    public_text["text"] = text;
    return public_text;
}

/* ------------------------------ New room ------------------------------ */

/* *
 * Implementación de makeRoomSuccess.
 * Regresa un JSON para avisar la creación exitosa del cuarto.
 */
json JsonMaker::makeRoomSuccess(string roomname){
    json room_succes;
    room_succes["type"] = "RESPONSE";
    room_succes["operation"] = "NEW_ROOM";
    room_succes["result"] = "SUCCESS";
    room_succes["extra"] = roomname;
    return room_succes;
}

/* *
 * Implementación de makeRoomSuccess.
 * Regresa un JSON para avisar que el nombre del cuarto ya existe.
 */
json JsonMaker::makeRoomExists(string roomname){
    json room_exists;
    room_exists["type"] = "RESPONSE";
    room_exists["operation"] = "NEW_ROOM";
    room_exists["result"] = "ROOM_ALREADY_EXISTS";
    room_exists["extra"] = roomname;
    return room_exists;
}

/* ------------------------------ Invite ------------------------------ */

/* *
 * Implementación de makeInvitation.
 * Regresa un JSON para invitar a un usuario a un cuarto.
 */
json JsonMaker::makeInvitation(string username, string roomname) {
    json invitation;
    invitation["type"] = "INVITATION";
    invitation["username"] = username;
    invitation["roomname"] = roomname;
    return invitation;
}

/* *
 * Implementación de makeInviteNoRoom.
 * Regresa un JSON para avisar que el cuarto no existe.
 */
json JsonMaker::makeInviteNoRoom(string roomname) {
    return JsonMaker::responseNoRoom("INVITE", roomname);
}

/* *
 * Implementación de makeInviteNoUser.
 * Regresa un JSON para avisar que el un usuario invitado no existe.
 */
json JsonMaker::makeInviteNoUser(string username) {
    return JsonMaker::responseNoUser("INVITE", username);
}

/* ------------------------------ Join room ------------------------------ */

/* *
 * Implementación de makeJoinSuccess.
 * Regresa un JSON para avisar que el un usuario invitado pudo unirse al cuarto.
 */
json JsonMaker::makeJoinSuccess(string roomname) {
    json join_success;
    join_success["type"] = "RESPONSE";
    join_success["operation"] = "JOIN_ROOM";
    join_success["result"] = "SUCCESS";
    join_success["extra"] = roomname;
    return join_success;
}

/* *
 * Implementación de makeJoinedRoom.
 * Regresa un JSON para avisar que un usuario se unió al cuarto.
 */
json JsonMaker::makeJoinedRoom(string roomname, string username) {
    json joined;
    joined["type"] = "JOINED_ROOM";
    joined["roomname"] = roomname;
    joined["username"] = username;
    return joined;
}

/* *
 * Implementación de makeJoinNoRoom.
 * Regresa un JSON para avisar que el cuarto a unirse no existe.
 */
json JsonMaker::makeJoinNoRoom(string roomname) {
    return JsonMaker::responseNoRoom("JOIN_ROOM", roomname);
}

/* *
 * Implementación de makeJoinNotInvited.
 * Regresa un JSON para avisar que el usuario no fue invitado al cuarto.
 */
json JsonMaker::makeJoinNotInvited(string roomname) {
    json not_invited;
    not_invited["type"] = "RESPONSE";
    not_invited["operation"] = "JOIN_ROOM";
    not_invited["result"] = "NOT_INVITED";
    return not_invited;
}

/* ------------------------------ Room users ------------------------------ */

/* *
 * Implementación de makeRoomUsers.
 * Regresa un JSON mostrando los usuarios en un cuarto.
 */
json JsonMaker::makeRoomUsers(string roomname, unordered_map<string, string> users_in_room) {
   json room_users;
   room_users["type"] = "ROOM_USER_LIST";
   room_users["roomname"] = roomname;
   room_users["users"] = users_in_room;
   return room_users;
}

/* *
 * Implementación de makeUsersNoRoom.
 * Regresa un JSON avisando que no existe ese cuarto.
 */
json JsonMaker::makeUsersNoRoom(string roomname) {
   return responseNoRoom("ROOM_USERS", roomname);
}

/* *
 * Implementación de makeRoomUsersNotJoined.
 * Regresa un JSON avisando que el usuario no se unió a ese cuarto.
 */
json JsonMaker::makeRoomUsersNotJoined(string roomname) {
   return reponseNotJoined("ROOM_USERS", roomname);
}

/* ------------------------------ Room text ------------------------------ */

/* *
 * Implementación de makeRoomTextFrom.
 * Regresa un JSON que incluye texto y será enviado a un cuarto.
 */
json JsonMaker::makeRoomTextFrom(string roomname, string username, string text) {
    json room_text;
    room_text["type"] = "ROOM_TEXT_FROM";
    room_text["roomname"] = roomname;
    room_text["username"] = username;
    room_text["text"] = text;
    return room_text;
}

/* *
 * Implementación de makeNoRoomTextFrom.
 * Regresa un JSON avisando que no existe ese cuarto.
 */
json JsonMaker::makeNoRoomTextFrom(string roomname) {
    return responseNoRoom("ROOM_TEXT", roomname);
}

/* *
 * Implementación de makeRoomTextNotJoined.
 * Regresa un JSON avisando que el usuario no se unió a ese cuarto.
 */
json JsonMaker::makeRoomTextNotJoined(string roomname) {
    return reponseNotJoined("ROOM_TEXT", roomname);
}

/* ------------------------------ LeftRoom ------------------------------ */

/* *
 * Implementación de makeLeftAdvice.
 * Regresa un JSON que advierte la salida de un usuario del cuarto.
 */
json JsonMaker::makeLeftAdvice(string roomname, string username) {
    json left_advice;
    left_advice["type"] = "LEFT_ROOM";
    left_advice["roomname"] = roomname;
    left_advice["username"] = username;
    return left_advice;
}

/* *
 * Implementación de makeNoRoomLeft.
 * Regresa un JSON avisando que no existe ese cuarto.
 */
json JsonMaker::makeNoRoomLeft(string roomname) {
    return responseNoRoom("LEAVE_ROOM", roomname);
}

/* *
 * Implementación de makeRoomLeftNotJoined.
 * Regresa un JSON avisando que el usuario no se unió a ese cuarto.
 */
json JsonMaker::makeRoomLeftNotJoined(string roomname) {
    return reponseNotJoined("LEAVE_ROOM", roomname);
}

/* ------------------------------ Disconnect ------------------------------ */

/* *
 * Implementación de makeDisconnectAdvice.
 * Regresa un JSON para notificar la desconexión de un usuario.
 */
json JsonMaker::makeDisconnectAdvice(string username){
    json disconnectAdvice;
    disconnectAdvice["type"] = "DISCONNECTED";
    disconnectAdvice["username"] = username;
    return disconnectAdvice;
}


