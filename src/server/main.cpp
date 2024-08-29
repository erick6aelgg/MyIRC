#include "Server.cpp"
#include <iostream>
#include <cstdlib>

using namespace std;

int main(int argc, char* argv[]) {
    // Verificar los argumentos de línea de comandos, recibe el puerto de los argumentos
    if (argc != 2) {
        cerr << "Uso: " << argv[0] << " <puerto>" << endl;
        return 0;
    }

    // Convierte el argumento del puerto de string a int
    int port = std::stoi(argv[1]);

    // Crear una instancia del servidor y comienza a aceptar conexiones
    Server server(port);
    server.start();

    return 0;
}