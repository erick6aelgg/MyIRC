using System;
using System.Text.Json;
using System.Text.Json.Serialization;

public abstract partial class JsonHandler{
    /* Para saber que usuario mando el mensaje. */
    protected string userName = "";

    /* Clase parcial que ayuda para la contextualización de la serialización. */
    [JsonSerializable(typeof(ResponseMessage))]
    [JsonSerializable(typeof(IdentifyMessage))]
    public partial class JsonContext : JsonSerializerContext{
    }

    /* Clase interna para la extructura del mensaje de respuesta. */
    public partial class ResponseMessage{
        public string type{ get; set;}
        public string operation{ get; set;}
        public string result{ get; set;}
        public string extra{ get; set;}
    }

    /* Clase interna para la extructura del mensaje de respuesta. */
    public partial class IdentifyMessage{
        public string type { get; set; } = "IDENTIFY";
        public string username { get; set; }
    }

    protected void HandleJson(string serverMessage){
        ResponseMessage sm = JsonSerializer.Deserialize<ResponseMessage>(serverMessage, JsonContext.Default.ResponseMessage);
        string type = sm.type;
        if(type.Equals("RESPONSE"))
            HandleResponse(sm);
        
    }

    private void HandleResponse(ResponseMessage responseMessage){
        string operation = responseMessage.operation;
        if(operation.Equals("IDENTIFY"))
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

    /* Método PrepareIdentify. */
    /* Prepara la identificación del usuario para enviar al servidor. */
    protected string PrepareIdentify(string name){
        IdentifyMessage message = new IdentifyMessage{
            username = name
        };
        return JsonSerializer.Serialize(message, JsonContext.Default.IdentifyMessage);
    }

    /* Método IdentifyResponse. */
    /* Maneja la respuesta del servidor ante el intento del usuario para identificarse. */
    protected bool IdentifyResponse(ResponseMessage responseMessage){
        //Console.WriteLine(response);
        return responseMessage.result.Equals("SUCCESS");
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
}