#include "Server.cpp"
#include <iostream>
#include <cstdlib>

using namespace std;

int main(int argc, char* argv[]) {
    // Verificar los argumentos de línea de comandos, recibe el puerto de los argumentos
    if (argc != 3) {
        cerr << "Uso: " << argv[0] << " <dirección Ip> " << "<puerto>" << endl << "(Se puede usar ::1 como dirección Ip)" << endl;
        return 0;
    }

    // Convierte el argumento del puerto de string a int
    string ip = argv[1];
    int port = stoi(argv[2]);
    // Crear una instancia del servidor y comienza a aceptar conexiones
    Server server(ip, port);
    server.start();

    return 0;
}