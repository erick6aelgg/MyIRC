/* Clase Client */
/* Permite la interacción de usuarios por medio de cadenas apoyandose de un servidor */

using System; //Evita tener que escribir System antes de salidas a la terminal o en delcaración de string
using System.IO; //Maneja opciones de entrada y salida en terminal
using System.Net.Sockets; //Para el uso de sockets
using System.Text; //Para Encoding.UTF8
using System.Text.Json; //Para el manejo de JSON
using System.Threading; //Para el manejo de Hilos

/* Hereda de JsonHandler para poder utilizar los métodos */
public class Client : JsonHandler{
    /* Atributos de la clase Client */
    private int serverPort;
    private string serverIp;
    private TcpClient tcpClient;
    private NetworkStream stream;
    private StreamWriter writer;
    private Thread readThread;
    private Thread writeThread;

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
            writer = new StreamWriter(stream, Encoding.UTF8);
            connection = true;

            readThread = new Thread(ReadMessages);
            writeThread = new Thread(HandleInput);

            Identify();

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
        }
    }

    public void CloseAll(){
        try{
            writer.Close();
            stream.Close();
            tcpClient.Close();
            Console.WriteLine("Se desconectó del servidor correctamente");
        }catch(Exception e){
            Console.WriteLine($"Error al desconectar: {e.Message}");
        }
    }

    /* Metodo HandleInput. */
    /* Maneja la entrada del usuario, la prepara y la envia al servidor. */
    public void HandleInput(){
        string usrInput;
        while(tcpClient.Connected && connection){
            try{
                usrInput = Console.ReadLine();
                if(usrInput.Length > 512)
                    Console.WriteLine("El límite de caracteres es de 512");
                else if(!string.IsNullOrEmpty(usrInput.Trim()) && usrInput.Split()[0].Equals("/help"))
                    PrintGray(CommandList());
                else
                    SendMessage(HandleMessage(usrInput));
            }catch(Exception e){
                Console.WriteLine($"Error no esperado: {e.Message}");
            }
        }
        if(connection == false)
            CloseAll();
    }

    private string HandleMessage(string message){
        if(!string.IsNullOrEmpty(message) && message.Trim()[0] == '/')
            return Command(message);
        return TextMessage(message);
    }

    

    /* Método SendMessage. */
    /* Recibe una cadena para enviarla al servidor. */
    /* Parámetro: string (El mensaje a enviar).  */
    protected void SendMessage(string message){
        if(tcpClient.Connected){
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

    private void ReadMessages(){
        while(tcpClient.Connected && connection){
            string message = ReciveMessage();
            HandleJson(message);

            if(string.IsNullOrEmpty(userName))
                Disconnect();   
        }
    }

    public string ReciveMessage(){
        byte[] buffer = new byte[1024];
        StringBuilder messageBuilder = new StringBuilder();
        int bytesRead;
        while(tcpClient.Connected && (bytesRead = stream.Read(buffer, 0, buffer.Length)) > 0){
            string message = Encoding.UTF8.GetString(buffer, 0, bytesRead);
            messageBuilder.Append(message);
            char lastChar = messageBuilder.ToString()[messageBuilder.ToString().Length -1];
            
            if(lastChar == '}')
                break;
        }
        return messageBuilder.ToString();
    }

    /*------Métodos para operaciones cliente/servidor------*/
    
    /* Método Identify */
    /* Realiza la identificación del usuario */
    protected void Identify(){
        Console.WriteLine("Por favor, indique su nombre de usuario (Máximo 8 caracteres)");
        string name = Console.ReadLine();

        if(string.IsNullOrEmpty(name)){
            Console.WriteLine("No puede dejar este espacio en blanco");
            return;
        }else if(name.Length > 8){
            Console.WriteLine("No exceda el límite de caracteres");
            return;
        }

        string messageIdentify = PrepareIdentify(name);
        SendMessage(messageIdentify);
    }

    private void Disconnect(){
        SendMessage(PrepareDisconnect());
    }

    /* -------------------- Métodos para mostrar los comandos del cliente -------------------- */

    private string CommandList(){
        return "-------------------- --------------------\n" +
               CommandFormat("---Comando---", "---Uso---") +
               CommandFormat("/disconnect", "Desconecta al usuario del servidor") +
               CommandFormat("/help", "Muestra la lista de comandos especiales") +
               "\n-------------------- ----------------------------------------------" +
               "\nNOTA: Si un comando se escribe mal, se enviará como mensaje público" +
               "\n-------------------------------------------------------------------";
    }

    private string CommandFormat(string command, string use){
        return string.Format("{0,-20} {1}", command, use) + "\n";
    }

}