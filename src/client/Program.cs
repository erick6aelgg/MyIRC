using System;

class Program
{
    static void Main(string[] args)
    {
        if (args.Length < 2)
        {
            Console.WriteLine("Uso: ./client <dirección IP> <puerto>");
            return;
        }

        string ipAddress = args[0];
        int port;
        if(!int.TryParse(args[1], out port)){
            Console.WriteLine("Asegurese de que l puerto sea un entero");
            return;
        }

        Client client = new Client(ipAddress, port);
        client.Connect();

    }
}