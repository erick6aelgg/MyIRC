/* Clase Client */
/* Permite la interacción de usuarios por medio de cadenas apoyandose de un servidor */

using System; //Evita tener que escribir System antes de salidas a la terminal o en delcaración de string
using System.IO; //Maneja opciones de entrada y salida en terminal
using System.Net.Sockets; //Para el uso de sockets
using System.Text.Json; //Para el manejo de JSON
using System.Threading; //Para el manejo de Hilos

/* Hereda de JsonHandler para poder utilizar los métodos */
public class Client : JsonHandler{
    /* Atributos de la clase Client */
    private int serverPort;
    private string serverIp;
    private TcpClient tcpClient;
    private StreamWriter writer;
    private StreamReader reader;
    //private Thread readThread;
    //private Thread writeThread;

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
            NetworkStream stream = tcpClient.GetStream();
            reader = new StreamReader(stream);
            writer = new StreamWriter(stream) {AutoFlush = true};

            while(string.IsNullOrEmpty(userName))
                Identify();

            //readThread = new Thread(ReadMessages);
            //writeThread = new Thread(HandleInput);

            //readThread.Start();
            //writeThread.Start();

            //readThread.Join();
            //writeThread.Join();

        }catch(SocketException se){
            Console.WriteLine($"Error de red: {se.Message}");
        }catch(IOException ioe){
            Console.WriteLine($"Error de en la entrada y/o salida: {ioe.Message}");
        }catch(Exception e){
            Console.WriteLine($"C3 Error no esperado: {e.Message}");
        }
    }

    /* Metodo HandleInput. */
    /* Maneja la entrada del usuario, la prepara y la envia al servidor. */
    private void HandleInput(){
        string usrInput;
        while((usrInput = Console.ReadLine()) != null){
            if(usrInput.Length > 512)
                Console.WriteLine("El límite de caracteres es de 512");
            else
                SendMessage(HandleMessage(usrInput));
        }
    }

    private string HandleMessage(string message){
        if(message.Trim()[0] == '/')
            return Command(message.Substring(1));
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
        while(tcpClient.Connected){
        string message = ReciveMessage();
            if(string.IsNullOrEmpty(userName))
                continue;   
            if(message != null)
                Console.WriteLine(message);
        }
    }

    protected string ReciveMessage(){
        return reader.ReadLine();
    }

    /*------Métodos para operaciones cliente/servidor------*/
    
    /* Método Identify */
    /* Realiza la identificación del usuario */
    protected void Identify(){
        Console.WriteLine("Por favor, indique su nombre de usuario (Máximo 8 caracteres)");
        string name = Console.ReadLine();

        if(string.IsNullOrEmpty(name))
            Console.WriteLine("No puede dejar este espacio en blanco");    
        else if(name.Length > 8)
            Console.WriteLine("No exceda el límite de caracteres");
            
        SendMessage(PrepareIdentify(name));
        
        if(!IdentifyResponse(ReciveMessage()))
            Console.WriteLine("El usuario ya existe");
        else{
            userName = name;
            Console.WriteLine("¡Bienvenido " + userName + "!");
        }
    }
}