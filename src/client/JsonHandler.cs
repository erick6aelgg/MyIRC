using System;
using System.Text.Json;
using System.Text.Json.Serialization;

public abstract partial class JsonHandler{
    /* Para saber que usuario mando el mensaje */
    protected string userName = "";

    /* Clase parcial que ayuda para la contextualización de la serialización */
    [JsonSerializable(typeof(ResponseMessage))]
    [JsonSerializable(typeof(IdentifyMessage))]
    public partial class JsonContext : JsonSerializerContext{
    }

    /* Clase interna para la extructura del mensaje de respuesta */
    public partial class ResponseMessage{
        public string Type{ get; set;}
        public string Operation{ get; set;}
        public string Result{ get; set;}
        public string Extra{ get; set;}
    }

    /* Clase interna para la extructura del mensaje de respuesta */
    public partial class IdentifyMessage{
        public string Type { get; set; } = "IDENTIFY";
        public string Username { get; set; }
    }

    /* Método PrepareIdentify */
    /* Prepara la identificación del usuario para enviar al servidor */
    protected string PrepareIdentify(string username){
        IdentifyMessage message = new IdentifyMessage{
            Username = username
        };

        return JsonSerializer.Serialize(message, JsonContext.Default.IdentifyMessage);
    }

    protected bool IdentifyResponse(string response){
        ResponseMessage rm = JsonSerializer.Deserialize<ResponseMessage>(response, JsonContext.Default.ResponseMessage);
        if(rm.Result.Equals("SUCCESS"))
            return true;
        return false;
    }

    protected string TextMessage(string message){
        string textMessage = message;

        return textMessage;
    }

    protected string Command(string message){
        string commandMessage = message;
        return commandMessage;
    }
}