#include "Server.cpp"
#include <iostream>
#include <string>
#include <stdexcept>
#include <cstdlib>

using namespace std;

int main(int argc, char* argv[]) {
    // Verificar los argumentos de línea de comandos, recibe el puerto de los argumentos
    if (argc != 3) {
        cerr << "Uso: " << argv[0] << " <dirección Ip> " << "<puerto>" << endl << "(Se puede usar ::1 como dirección Ip)" << endl;
        return 0;
    }

    // Convierte el argumento del puerto de string a int, si no es IPv6, lo mapea<
    string ip = argv[1];
    if(ip.find(':') == string::npos)
        ip = "::ffff:" + ip;

    int port;
    try{    
        port = stoi(argv[2]);
    }catch(invalid_argument& ia){
        cerr << "Aesgurese de ingresar un número entero en el puerto" << endl;
    }catch(out_of_range& oor){
        cerr << "Aesgurese de ingresar un número válido en el puerto" << endl;
    }
    // Crear una instancia del servidor y comienza a aceptar conexiones
    try{
        Server server(ip, port);
        server.start();
    }catch(const exception& e){
        cerr << "Excepción atrapada: " << e.what() << endl;
    }
    return 0;
}