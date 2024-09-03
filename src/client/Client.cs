/* Clase Client */
/* Permite la interacción de usuarios por medio de cadenas apoyandose de un servidor */

using System; //Evita tener que escribir System antes de salidas a la terminal o en delcaración de string
using System.IO; //Maneja opciones de entrada y salida en terminal
using System.Net.Sockets; //Para el uso de sockets
using System.Text.Json; //Para el manejo de JSON

public class Client{
    /* Atributos de la clase Client*/
    private int serverPort;
    private string serverIp;
    private TcpClient tcpClient;
    private StreamWriter writer;
    private StreamReader reader;

    /* Métodos de la clase Client*/
    public Client(int serverPort, string serverIp){
        this.serverPort = serverPort;
        this.serverId = serverId;
    }
}