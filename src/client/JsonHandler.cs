/*
    Clase abstarcta JsonHandler
    Clase no instanciable para guardar lo métodos que manejan los Json 
*/

using System; // Operaciones del sistema
using System.Text; //Para Encoding.UTF8.
using System.Text.Json; //manejo de Json.
using System.Text.Json.Serialization; // Serialización de Json.
using System.Security.Cryptography; //Para el hash del color en la terminal.
using System.Collections.Generic; //Para el diccionario de la lista de usuarios.

public abstract partial class JsonHandler{
    /* Para saber que usuario mando el mensaje. */
    protected string userName = "";

    /* Clase parcial que ayuda para la contextualización de la serialización. */
    [JsonSerializable(typeof(JsonMessage))]
    [JsonSerializable(typeof(ResponseMessage))]
    public partial class JsonContext : JsonSerializerContext{}

    /* Clase interna parcial para la estructura de mensajes a enviar. */
    public partial class JsonMessage{
        public string type{ get; set; } //Tipo de mensaje
        public string username{ get; set; } //Usuario que lo envía
        public string status { get; set; } //Estado del en que estará el usuario
        public string text { get; set; } //Texto que envía el usuario
        public string roomname { get; set; } //Nombre del cuarto
        public List<string> usernames { get; set; } //Lista de nombres usuarios a invitar

        public Dictionary<string, string> users { get; set; } //Lista de usuarios SOLO LO USA EL SERVIDOR
    }

    /* Clase interna parcial para la estructura de mensajes a recibir. */
    public partial class ResponseMessage{
        public string type{ get; set; } = "RESPONSE"; //Tipo de mensaje, ya esta definido.
        public string operation{ get; set; } //Operación a la que se respondió
        public string result{ get; set; } //Resultado de la operación
        public string extra{ get; set; } //Mensaje extra del servidor
    }

    /* -------------------- Método abstracto para desconectar al cliente -------------------- */

    /* Desconecta al cliente sin necesidad de enviar un JSON */
    protected abstract void Disconnect();

    /* -------------------- Métodos personalizados -------------------- */

    private string SearializeToJson<T>(T t){
        var options = new JsonSerializerOptions
        {
            DefaultIgnoreCondition = JsonIgnoreCondition.WhenWritingNull //Omite los campos en null.
        };
        return JsonSerializer.Serialize(t, options);
    }

    /* -------------------- Manejo de la entrada -------------------- */

    /* Método TextMessage. */
    /* Para enviar la entrada de usuario al servidor como un mensaje de texto. */
    protected string TextMessage(string message){
        JsonMessage JsonMessage = new JsonMessage{
            type = "PUBLIC_TEXT",
            text = message
        };
        return SearializeToJson<JsonMessage>(JsonMessage);
    }

    /* Método Command. */
    /* Identifica el comando que solicita el usuario y lo maneja. */
    protected string Command(string message){
        message = message.Trim();
        int firstSpace = message.IndexOf(' ');
        string command = firstSpace == -1 ? message : message.Substring(0, firstSpace);

        if(command.Equals("\\status"))
            return PrepareStatus(message.Substring(firstSpace + 1));

        if(command.Equals("\\users"))
            return PrepareUsers();

        if(command.Equals("\\invite")){
            return invitations(message);
        }

        {
            int parent1 = message.IndexOf('(');
            int parent2 = message.IndexOf(')');
            {
                int secondSpace = message.IndexOf(' ', parent2+1);
                if(command.Equals("\\text") && secondSpace != -1 && parent1 < parent2) 
                    return PrepareText(message.Substring(parent1+1, parent2-parent1-1 ) , message.Substring(secondSpace+1));

                if(command.Equals("\\room_text") && secondSpace != -1 && parent1 < parent2) 
                    return PrepareRoomText(message.Substring(parent1+1, parent2-parent1-1 ) , message.Substring(secondSpace+1));
            }
            if(command.Equals("\\new_room") && parent1 < parent2) 
                return PrepareNewRoom(message.Substring(parent1+1, parent2-parent1-1 ));

            if(command.Equals("\\join_room") && parent1 < parent2) 
                return PrepareJoinRoom(message.Substring(parent1+1, parent2-parent1-1 ));

            if(command.Equals("\\room_users") && parent1 < parent2) 
                return PrepareRoomUsers(message.Substring(parent1+1, parent2-parent1-1 ));

            if(command.Equals("\\leave_room") && parent1 < parent2) 
                return PrepareLeaveRoom(message.Substring(parent1+1, parent2-parent1-1 ));
        }

        if(command.Equals("\\disconnect") || command.Equals("\\quit"))
            return PrepareDisconnect();

        return TextMessage(message);
    }

    private string invitations(string message){
        int parenth1 = message.IndexOf('(');
        int parenth2 = message.IndexOf(')');

        if(parenth1 > parenth2)
            return TextMessage(message);

        string roomName = message.Substring(parenth1+1, parenth2-parenth1-1);

        List<string> users = new List<string>();
        int clasp1 = message.IndexOf('[');
        int clasp2 = message.IndexOf(']');
        
        if(clasp1 > clasp2)
            return TextMessage(message);

        int i = clasp1 + 1;  
        while(i != -1){
            parenth1 = message.IndexOf('(', i);
            parenth2 = message.IndexOf(')', i);
            
            if(parenth1 > parenth2)
                return TextMessage(message);

            users.Add(message.Substring(parenth1+1, parenth2-parenth1-1));

            i = message.IndexOf(' ', parenth2+1);
        }

        return PrepareInvite(roomName, users);
    }

    /* -------------------- Preparar Json a enviar -------------------- */

    /* Método PrepareIdentify. */
    /* Prepara la identificación del usuario para enviar al servidor. */
    protected string PrepareIdentify(string name){
        JsonMessage identifyMessage = new JsonMessage{
            type = "IDENTIFY",
            username = name
        };
        return SearializeToJson<JsonMessage>(identifyMessage);
    }

    protected string PrepareStatus(string stat){
        JsonMessage statusMessage = new JsonMessage{
            type = "STATUS",
            status = stat
        };
        return SearializeToJson<JsonMessage>(statusMessage);
    }

    protected string PrepareUsers(){
        JsonMessage usersMessage = new JsonMessage{
            type = "USERS"
        };
        return SearializeToJson<JsonMessage>(usersMessage);
    }

    protected string PrepareText(string userToSend, string txt){
        JsonMessage textMessage = new JsonMessage{
            type = "TEXT",
            username = userToSend,
            text = txt
        };
        return SearializeToJson<JsonMessage>(textMessage);
    }

    protected string PrepareNewRoom(string roomName){
        JsonMessage newRoom = new JsonMessage{
            type = "NEW_ROOM",
            roomname = roomName
        };
        return SearializeToJson<JsonMessage>(newRoom);
    }

    protected string PrepareInvite(string roomName, List<string> invitations){
        JsonMessage invite = new JsonMessage{
            type = "INVITE",
            roomname = roomName,
            usernames = invitations
        };
        return SearializeToJson<JsonMessage>(invite);
    }

    protected string PrepareJoinRoom(string roomName){
        JsonMessage joinRoom = new JsonMessage{
            type = "JOIN_ROOM",
            roomname = roomName
        };
        return SearializeToJson<JsonMessage>(joinRoom);
    }

    protected string PrepareRoomUsers(string roomName){
        JsonMessage roomUsers = new JsonMessage{
            type = "ROOM_USERS",
            roomname = roomName
        };
        return SearializeToJson<JsonMessage>(roomUsers);
    }

    protected string PrepareRoomText(string roomName, string txt){
        JsonMessage roomText = new JsonMessage{
            type = "ROOM_TEXT",
            roomname = roomName,
            text = txt
        };
        return SearializeToJson<JsonMessage>(roomText);
    }

    protected string PrepareLeaveRoom(string roomName){
        JsonMessage leaveRoom = new JsonMessage{
            type = "LEAVE_ROOM",
            roomname = roomName
        };
        return SearializeToJson<JsonMessage>(leaveRoom);
    }

    protected string PrepareDisconnect(){
        Disconnect();
        JsonMessage disconnectMessage = new JsonMessage{
            type = "DISCONNECT"
        };
        return SearializeToJson<JsonMessage>(disconnectMessage);
    }

    /* -------------------- Recepción de JSON -------------------- */

    /* Maneja un mensaje del servidor a manera de Json */
    protected void HandleJson(string serverMessage){
        if(string.IsNullOrEmpty(serverMessage))
            return;

        try{
            JsonMessage jm = JsonSerializer.Deserialize<JsonMessage>(serverMessage, JsonContext.Default.JsonMessage);
            string type = jm.type;
            if(type.Equals("RESPONSE")){
                ResponseMessage rm = JsonSerializer.Deserialize<ResponseMessage>(serverMessage, JsonContext.Default.ResponseMessage);
                HandleResponse(rm);
            }else if(type.Equals("NEW_USER")){
                ColoredUserNameMessage(jm.username, "SERVIDOR: ¡", " se ha unido!");
            }else if(type.Equals("NEW_STATUS")){
                ColoredUserNameStatus(jm.username, jm.status, "SERVIDOR: Se actualizó el estado de ", " a ");
            }else if(type.Equals("USER_LIST")){
                UsersList(jm.users);
            }else if(type.Equals("TEXT_FROM")){
                ColoredUserNameMessage(jm.username, "Mensaje de ", ": " + jm.text);
            }else if(type.Equals("PUBLIC_TEXT_FROM")){
                HandlePublicText(jm);
            }else if(type.Equals("INVITATION")){
                ColoredUserNameMessage(jm.username, "SERVIDOR: Tienes una invitación de: ", " para unirte a \"" + jm.roomname + "\"");
            }else if(type.Equals("JOINED_ROOM")){
                ColoredUserNameMessage(jm.username, "SERVIDOR: ", " se unió al cuarto \"" + jm.roomname + "\"");
            }else if(type.Equals("ROOM_USER_LIST")){
                PrintGray("Usuarios en el cuarto: \"" + jm.roomname + "\"");
                UsersList(jm.users);
            }else if(type.Equals("ROOM_TEXT_FROM")){
                HandleRoomText(jm);
            }else if(type.Equals("LEFT_ROOM")){
                ColoredUserNameMessage(jm.username, "SERVIDOR: ", " salió del cuarto \"" + jm.roomname + "\"");
            }else if(type.Equals("DISCONNECTED")){
                ColoredUserNameMessage(jm.username, "SERVIDOR: ", " se ha desconectado :c");
            }else{
                Console.WriteLine("Se desconoce el type, se desconectará por precaución.");
                Disconnect();
            }
        }catch(JsonException je){
            Console.WriteLine($"Error en la recepción del JSON: {je.Message}");
            Console.WriteLine("Se desconectará por precaución");
            Disconnect();
        }
    }
    
    /* Método HandleResponse. */
    /* Maneja la respuesta del servidor ante una solicitud especial. */
    private void HandleResponse(ResponseMessage responseMessage){
        try{
            string operation = responseMessage.operation;
            if(operation.Equals("IDENTIFY")){
                IdentifyResponse(responseMessage);    
            }else if(operation.Equals("TEXT")){
                PrintGray("No se encontró el siguiente usuario: " + responseMessage.extra);
            }else if(operation.Equals("NEW_ROOM")){
                string result = responseMessage.result;
                string extra = responseMessage.extra;
                if(result.Equals("SUCCESS")){
                    PrintGray("¡Se creó el cuarto \"" + extra + "\" con éxito!");
                }else{
                    PrintGray("El cuarto \"" + extra + "\" ya existe");
                }
            }else if(operation.Equals("INVITE")){
                string result = responseMessage.result;
                string extra = responseMessage.extra;
                if(result.Equals("NO_SUCH_ROOM")){
                    PrintGray("No se encontró el cuarto \"" + extra + "\"");
                }else{
                    PrintGray("No se encontró el usuario: " + extra);
                }
            }else if(operation.Equals("JOIN_ROOM")){
                string result = responseMessage.result;
                string extra = responseMessage.extra;
                if(result.Equals("SUCCESS")){
                    PrintGray("¡Te uniste al cuarto \"" + extra + "\" con éxito!");
                }else if (result.Equals("NO_SUCH_ROOM")){
                    PrintGray("El cuarto \"" + extra + "\" no existe");
                }else{
                    PrintGray("No fuiste invitado al cuarto \"" + extra + "\"");
                }
            }else if(operation.Equals("ROOM_USERS")) {
                NoRoom_NotJoined(responseMessage);
            }else if(operation.Equals("ROOM_TEXT")) {
                NoRoom_NotJoined(responseMessage);
            }else if(operation.Equals("LEAVE_ROOM")) {
                NoRoom_NotJoined(responseMessage);
            }else if(operation.Equals("INVALID")) {
                Console.WriteLine("Operación inválida.");
                Disconnect();
            }
        }catch(JsonException je){
            Console.WriteLine($"Error en la recepción del JSON: {je.Message}");
            Console.WriteLine("Se desconectará por precaución");
            Disconnect();
        }
    }

    protected void NoRoom_NotJoined(ResponseMessage responseMessage){
        string result = responseMessage.result;
        string extra = responseMessage.extra;
        if(result.Equals("NO_SUCH_ROOM")){
            PrintGray("El cuarto \"" + extra + "\" no existe");
        }else{
            PrintGray("No te has unido al cuarto \"" + extra + "\"");
        }
    }

    /* Método IdentifyResponse. */
    /* Maneja la respuesta del servidor ante el intento del usuario para identificarse. */
    protected void IdentifyResponse(ResponseMessage responseMessage){
        if(responseMessage.result.Equals("SUCCESS")){
            string name = responseMessage.extra;
            userName = name;
            ColoredUserNameMessage(userName, "!Bienvenido " , "!");
            PrintGray("Escriba \"\\help\" para conocer la lista de comandos especiales");
        }else{
            Console.WriteLine("El usuario ya existe");
            Disconnect();
        }
    }

    protected void UsersList(Dictionary<string, string> users){
        foreach(KeyValuePair<string, string> us in users)
            ColoredUserNameStatus(us.Key, us.Value, "Usuario: ", " Estado: ");
    }

    /* Método HandlePublicText. */
    /* Imprime en pantalla el nombre del usuario que envió un mensaje y el mensaje. */
    private void HandlePublicText(JsonMessage jsonMessage){
        string usr = jsonMessage.username;
        string msj = jsonMessage.text;
        ColoredUserNameMessage(usr, "", ": " + msj);
    }

    private void HandleRoomText(JsonMessage jsonMessage){
        string room = jsonMessage.roomname;
        string usr = jsonMessage.username;
        string msj = jsonMessage.text;
        ColoredUserNameMessage(usr, "["+ room + "]", ": " + msj);
    }

    /* -------------------- Colores en la terminal para los usuarios y sus estados -------------------- */

    /* Método para imprimir con color gris */
    protected void PrintGray(string str){
        Console.ForegroundColor = ConsoleColor.Gray;
        Console.WriteLine(str);
        Console.ResetColor();
    }

    /* Método para imprimir con color verde */
    protected void PrintGreen(string str){
        Console.ForegroundColor = ConsoleColor.Green;
        Console.WriteLine(str);
        Console.ResetColor();
    }

    /* Método para imprimir con color amarillo */
    protected void PrintYellow(string str){
        Console.ForegroundColor = ConsoleColor.Yellow;
        Console.WriteLine(str);
        Console.ResetColor();
    }

    /* Método para imprimir con color amarillo */
    protected void PrintRed(string str){
        Console.ForegroundColor = ConsoleColor.Red;
        Console.WriteLine(str);
        Console.ResetColor();
    }

    /* Color personalizado según el usuario */
    private void ColoredUserName(string user, string pre = "", string final = ""){
        if(!string.IsNullOrEmpty(pre))
            Console.Write(pre);
        
        int hash = ConsistentHash(user);
        ConsoleColor[] colors = (ConsoleColor[])ConsoleColor.GetValues(typeof(ConsoleColor));
        colors = Array.FindAll(colors, c => c!= ConsoleColor.Gray && c != ConsoleColor.Black && c != ConsoleColor.White && c!= ConsoleColor.DarkGray);
        int colorIndex = Math.Abs(hash % colors.Length);
        Console.ForegroundColor = colors[colorIndex];
        Console.Write(user);

        Console.ResetColor();
        if(!string.IsNullOrEmpty(final))
            Console.Write(final);
    }

    /* Color personalizado según el usuario, con salto de linea */
    private void ColoredUserNameMessage(string user, string pre = "", string final = ""){
        ColoredUserName(user, pre, final);
        Console.WriteLine();
    }

    /* Color personalizado según el usuario y su estado en un color determinado */
    private void ColoredUserNameStatus(string user, string status, string pre = "", string final = ""){
        ColoredUserName(user, pre, final);
        PrintUserStatus(status);
    }

    /* Color para imprimir el estado */
    private void PrintUserStatus(string status){
        if(status.Equals("ACTIVE"))
            PrintGreen(status);
        else if(status.Equals("AWAY"))
            PrintYellow(status);
        else if(status.Equals("BUSY"))
            PrintRed(status);
        else
            Console.WriteLine(status);
    }

    /* Se hace un hash según el nombre de usuario */
    private int ConsistentHash(string user){
        using (MD5 md5 = MD5.Create()){
            byte[] bytes = md5.ComputeHash(Encoding.UTF8.GetBytes(user));
            return BitConverter.ToInt32(bytes, 0);
        }
    }
}