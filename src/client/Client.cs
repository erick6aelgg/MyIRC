/* 
    Clase Client
    Permite la interacción de usuarios por medio de cadenas apoyandose de un servidor 
*/

using System; // Operaciones del sistema.
using System.IO; // Maneja opciones de entrada y salida en terminal.
using System.Net.Sockets; // Para el uso de sockets.
using System.Text; // Para Encoding.UTF8.
using System.Text.Json; // Para el manejo de JSON.
using System.Threading; // Para el manejo de Hilos.

/* Hereda de JsonHandler para poder utilizar los métodos */
public class Client : JsonHandler{
    /* Atributos de la clase Client */
    private int serverPort;
    private string serverIp;
    private TcpClient tcpClient;
    private NetworkStream stream;
    private Thread readThread;
    private Thread writeThread;
    private bool connection;

    /* Constructor de la clase Client */
    public Client(string serverIp, int serverPort ){
        this.serverIp = serverIp;
        this.serverPort = serverPort;
    }

    /* Metodo Connect. */
    /* Realiza la conexión cliente-servidor. */
    public void Connect(){
        try{
            tcpClient = new TcpClient(serverIp, serverPort);
            stream = tcpClient.GetStream();
            connection = true;

            readThread = new Thread(ReadMessages);
            writeThread = new Thread(HandleInput);

            readThread.Start();
            writeThread.Start();
        }catch(SocketException se){
            Console.WriteLine($"Error de red: {se.Message}");
        }catch(IOException ioe){
            Console.WriteLine($"Error de en la entrada y/o salida: {ioe.Message}");
        }catch(Exception e){
            Console.WriteLine($"Error no esperado: {e.Message}");
        }finally{
            if(readThread.IsAlive)
                readThread.Join();
            if(writeThread.IsAlive)
                writeThread.Join();

            CloseAll();
        }
    }

    public void CloseAll(){
        try{
            stream.Close();
            tcpClient.Close();
            Console.WriteLine("Se desconectó del servidor correctamente.");
        }catch(Exception e){
            Console.WriteLine($"Error al desconectarse del servidor: {e.Message}");
        }
    }

    /* Metodo HandleInput. */
    /* Maneja la entrada del usuario, la prepara y la envia al servidor. */
    public void HandleInput(){
        //Se pide identificar
        Identify();
        
        //Espera a la respuesta de identificación
        while(string.IsNullOrEmpty(userName) && connection){
            Thread.Sleep(50);
        }

        string usrInput;
        while(tcpClient.Connected && connection){
            try{
                usrInput = Console.ReadLine();
                if(usrInput.Length > 512)
                    PrintGray("El límite de caracteres es de 512");
                else if(string.IsNullOrEmpty(usrInput.Trim()))
                    PrintGray("No puedes enviar texto vacío");
                else if(!string.IsNullOrEmpty(usrInput.Trim()) && usrInput.Split()[0].Equals("\\help"))
                    PrintGray(CommandList());
                else if(!string.IsNullOrEmpty(userName))
                    SendMessage(HandleMessage(usrInput));
            }catch(Exception e){
                Console.WriteLine($"Error no esperado: {e.Message}");
            }
        }
    }

    private string HandleMessage(string message){
        if(!string.IsNullOrEmpty(message) && message.Trim()[0] == '\\')
            return Command(message);
        return TextMessage(message);
    }

    /* Método SendMessage. */
    /* Recibe una cadena para enviarla al servidor. */
    /* Parámetro: string (El mensaje a enviar).  */
    protected void SendMessage(string message){
        if(tcpClient.Connected && stream.CanWrite){
            try{
                byte[] data = Encoding.UTF8.GetBytes(message);
                stream.Write(data, 0, data.Length);
                stream.Flush();
            }catch(IOException ioe){
                Console.WriteLine($"Ocurrió un error enviándo el mensaje al servidor: {ioe.Message}");
            }catch(ObjectDisposedException ode){
                Console.WriteLine($"Se cerró el flujo: {ode.Message}");
            }catch(Exception e){
                Console.WriteLine($"Error no esperado: {e.Message}");
            }
        }
    }

    private void ReadMessages(){
        while(tcpClient.Connected && connection){
            string message = ReciveMessage();
            HandleJson(message); 
        }
    }

    public string ReciveMessage(){
        byte[] buffer = new byte[1024];
        StringBuilder messageBuilder = new StringBuilder();
        int bytesRead;
        try{
            while(tcpClient.Connected && (bytesRead = stream.Read(buffer, 0, buffer.Length)) > 0){
                string message = Encoding.UTF8.GetString(buffer, 0, bytesRead);
                messageBuilder.Append(message);
                char lastChar = messageBuilder.ToString().Trim()[messageBuilder.ToString().Length -1];

                if(lastChar == '}' || connection == false)
                    break;
            }
        }catch(SocketException se){
            Console.WriteLine($"Al parecer cerró el socket durante la lectura: {se.Message}");
        }

        return messageBuilder.ToString();
    }

    /*------Métodos para operaciones cliente/servidor------*/
    
    /* Método Identify */
    /* Realiza la identificación del usuario */
    protected void Identify(){
        Console.WriteLine("Por favor, indique su nombre de usuario (Máximo 8 caracteres)");
        string name = "";

        name = Console.ReadLine();
            
        if(string.IsNullOrEmpty(name))
            Console.WriteLine("No puede dejar este espacio en blanco");
            

        if(name.Length > 8)
            Console.WriteLine("No exceda el límite de caracteres");
            

        string messageIdentify = PrepareIdentify(name);
        PrintGray("Esperando respuesta del servidor...");
        SendMessage(messageIdentify);
    }

    /* Desconexión del cliente */
    protected override void Disconnect(){
        connection = false;
    }

    /* -------------------- Métodos para mostrar los comandos del cliente -------------------- */

    private string CommandList(){
        return "------------------------------ ------------------------------\n" +
               CommandFormat("---Comando---", "---Uso---") +
               CommandFormat("\\status <Estado>", "Cambia el estado del usuario (ACTIVE, AWAY, BUSY).") +
               CommandFormat("\\users", "Muestra la lista de usuarios conectados al servidor.") +
               CommandFormat("\\text <(Destinatario)>", "Envía un mensaje privado a un usuario en el servidor.") +
               CommandFormat("\\new_room <(Nombre del Cuarto)>", "Se crea un nuevo cuarto.") +
               CommandFormat("\\invite <(Nombre del Cuarto)> <[(usr1) (usr2) ...]>", "Se invita a los uauarios a un cuarto.") +
               CommandFormat("\\join_room <(Nombre del Cuarto)>", "Te unes a al cuarto señalado.") +
               CommandFormat("\\room_users <(Nombre del Cuarto)>", "Muestra los usuarios en un cuarto.") +
               CommandFormat("\\room_text <(Nombre del Cuarto)>", "Envía un mensaje a los usuarios de un cuarto.") +
               CommandFormat("\\leave_room <(Nombre del Cuarto)>", "Se sale de cuarto.") +
               CommandFormat("\\disconnect", "Desconecta al usuario del servidor.") +
               CommandFormat("\\quit", "Desconecta al usuario del servidor.") +
               CommandFormat("\\help", "Muestra la lista de comandos especiales.") +
               "\n------------------------------ -------------------------------------" +
               "\nNOTA: Si un comando se escribe mal, se enviará como mensaje público." +
               "\nNOTA: Los usuarios y cuartos se escriben entre paréntesis." +
               "\nNOTA: Ignorar los pico paréntesis \"<\" y \">\"." +
               "\n-------------------------------------------------------------------_";
    }

    private string CommandFormat(string command, string use){
        return string.Format("{0,-30} {1}", command, use) + "\n";
    }

}