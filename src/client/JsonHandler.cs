using System;
using System.Text.Json;
public abstract class JsonHandler{
    /* Para saber que usuario mando el mensaje */
    protected string userName = "";



    /* Clase interna para la extructura del mensaje de respuesta */
    protected class ResponseMessage{
        public string Type{ get; set;}
        public string Operation{ get; set;}
        public string Result{ get; set;}
        public string Extra{ get; set;}
    }

    /* Clase interna para la extructura del mensaje de respuesta */
    protected class IdentifyMessage{
        public string Type { get; set; } = "IDENTIFY";
        public string Username { get; set; }
    }

    /* Método PrepareIdentify */
    /* Prepara la identificación del usuario para enviar al servidor */
    protected string PrepareIdentify(string name){
        IdentifyMessage message = new{
            Username = userName
        };

        return JsonSerializer.Serialize(message);
    }

    protected bool IdentifyResponse(string response){
        ResponseMessage rm = JsonSerializer.Deserialize<ResponseMessage>(response);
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