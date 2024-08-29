#include "Client.cpp"
#include <iostream>

using namespace std;

int main(int argc, char* argv[]) {
    // Verificar el número de argumentos
    if (argc != 3) {
        cerr << "Uso: " << argv[0] << " <IP del servidor> <puerto>" << endl;
        return 1;
    }

    // Leer argumentos
    string serverIp = argv[1];
    int serverPort = stoi(argv[2]); // Convertir el puerto de string a entero

    try {
        // Crear y conectar el cliente
        Client client(serverIp, serverPort);
        client.connectToServer();

        cout << "Conectado al servidor " << serverIp << " en el puerto " << serverPort << endl;

         // Crear hilos para manejar la entrada del usuario y la recepción de mensajes
        thread receiveThread(&Client::receiveMessages, &client);
        thread inputThread(&Client::handleUserInput, &client);

        // Unir los hilos antes de salir
        receiveThread.join();
        inputThread.join();
        
    } catch (const runtime_error& e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }

    return 0;
}
