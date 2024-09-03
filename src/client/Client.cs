/* Clase Client */
/* Permite la interacción de usuarios por medio de cadenas apoyandose de un servidor */

using System; //Evita tener que escribir System antes de salidas a la terminal o en delcaración de string
using System.IO; //Maneja opciones de entrada y salida en terminal
using System.Net.Sockets; //Para el uso de sockets
using System.Text.Json; //Para el manejo de JSON

public class Client{
    /* Atributos de la clase Client */
    private int serverPort;
    private string serverIp;
    private TcpClient tcpClient;
    private StreamWriter writer;
    private StreamReader reader;

    /* Constructor de la clase Client */
    public Client(int serverPort, string serverIp){
        this.serverPort = serverPort;
        this.serverIp = serverIp;
    }

    /* Metodo Connect. */
    /* Realiza la conexión cliente-servidor. */
    public void Connect(){
        try{
            tcpClient = new TcpClient(serverIp, serverPort);
            NetworkStream stream = tcpClient.GetStream();
            reader = new StreamReader(stream);
            writer = new StreamWriter(stream);

            HandleInput();
        }catch(SocketException se){
            Console.WriteLine($"Error de red: {se.Message}");
        }catch(IOException ioe){
            Console.WriteLine($"Error de en la entrada y/o salida: {ioe.Message}");
        }catch(Exception e){
            Console.WriteLine($"Error no esperado: {e.Message}");
        }
    }

    /* Metodo HandleInput. */
    /* Maneja	la entrada del usuario y la prepara para enviar	al servidor. */
    private void HandleInput(){
        string usrInput;
        while((usrInput = Console.ReadLine()) != null){
            if(usrInput.Length > 512)
                Console.WriteLine("El límite de caracteres es de 512");
            else
            SendMessage(usrInput);
        }
    }

    /* Método SendMessage. */
    /* Recibe una cadena para enviarla al servidor. */
    /* Parámetro: (string: El mensaje a enviar).  */
    private void SendMessage(string message){
        try{
            writer.WriteLine(message);
            writer.Flush();
        }catch(IOException ioe){
            Console.WriteLine($"Ocurrió un error enviándo el mensaje al servidor: {ioe.Message}");
        }catch(ObjectDisposedException ode){
            Console.WriteLine($"Se cerró el flujo: {ode.Message}");
        }catch(Exception e){
            Console.WriteLine($"Error no esperado: {e.Message}");
        }
    }
}