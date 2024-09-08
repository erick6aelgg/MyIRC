using System;
using System.Text.Json;
using System.Text.Json.Serialization;

public abstract partial class JsonHandler{
    /* Para saber que usuario mando el mensaje. */
    protected string userName = "";

    /* Clase parcial que ayuda para la contextualización de la serialización. */
    [JsonSerializable(typeof(ClientMessage))]
    [JsonSerializable(typeof(ResponseMessage))]
    [JsonSerializable(typeof(IdentifyMessage))]
    public partial class JsonContext : JsonSerializerContext{}

    /* Clase interna parcial para la estructura de mensajes a enviar. */
    public partial class ClientMessage{
        public string type{ get; set;} //Tipo de mensaje
        public string username{ get; set;} //Usuario que lo envía
        public string status { get; set; } //Estado del en que estará el usuario
        public string text { get; set; } //Texto que envía el usuario
        public string roomname { get; set; } //Nombre del cuarto
        public string usernames { get; set; } //Lista de usuarios
    }

    /* Clase interna parcial para la estructura de mensajes a recibir. */
    public partial class ResponseMessage{
        public string type{ get; set;} = "RESPONSE";
        public string operation{ get; set;} //Operación a la que se respondió
        public string result{ get; set;} //Resultado de la operación
        public string extra{ get; set;} //Mensaje extra del servidor
    }

    /* -------------------- Métodos personalizados -------------------- */

    private string SearialzeToJson<T>(T t){
        var options = new JsonSerializerOptions
        {
            DefaultIgnoreCondition = JsonIgnoreCondition.WhenWritingNull,//Omite los campos en null.
            WriteIndented = true // Realiza una identación.
        };
        return JsonSerializer.Serialize(t, options);
    }

    /* -------------------- Envío de JSON -------------------- */

    /* Método PrepareIdentify. */
    /* Prepara la identificación del usuario para enviar al servidor. */
    protected string PrepareIdentify(string name){
        ClientMessage message = new ClientMessage{
            type = "IDENTIFY",
            username = name
        };
        return SearialzeToJson<ClientMessage>(message);
    }

    /* Método TextMessage. - FALTA */
    /* Para enviar la entrada de usuario al servidor como un mensaje de texto. */
    protected string TextMessage(string message){
        string textMessage = message;
        return textMessage;
    }

    /* Método Command. - FALTA*/
    /* Identifica el comando que solicita el usuario y lo maneja. */
    protected string Command(string message){
        string commandMessage = message;
        return commandMessage;
    }

    protected string PrepareDisconnect(){
        ClientMessage message = new ClientMessage{
            type = "DISCONNECT"
        };
        return SearialzeToJson<ClientMessage>(message);
    }

    /* -------------------- Recepción de JSON -------------------- */

    /* Maneja un mensaje del servidor a manera de Json */
    protected void HandleJson(string serverMessage){
        ResponseMessage sm = JsonSerializer.Deserialize<ResponseMessage>(serverMessage, JsonContext.Default.ResponseMessage);
        string type = sm.type;
        if(type.Equals("RESPONSE"))
            HandleResponse(sm);
    }
    
    private void HandleResponse(ResponseMessage responseMessage){
        string operation = responseMessage.operation;
        if(operation.Equals("IDENTIFY")){
            if(IdentifyResponse(responseMessage)){
                string name = responseMessage.extra;
                if(!string.IsNullOrEmpty(userName)){
                    userName = name;
                    Console.WriteLine("Tu nuevo usuario es: " + userName);
                }
                else{
                    userName = name;
                    Console.WriteLine("¡Bienvenido " + userName + "!");
                }
            }else
                Console.WriteLine("El usuario ya existe");
        }
    }

    /* Método IdentifyResponse. */
    /* Maneja la respuesta del servidor ante el intento del usuario para identificarse. */
    protected bool IdentifyResponse(ResponseMessage responseMessage){
        //Console.WriteLine(response);
        return responseMessage.result.Equals("SUCCESS");
    }
}