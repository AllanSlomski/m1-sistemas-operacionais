#include <iostream>
#include <cstdlib>
#include <vector>
#include <string>
#include <cstring>

#include <sys/types.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

#define PATH "/tmp/pipe_bd"

using namespace std;

int main() {
    int sockfd, len;
    struct sockaddr_un remote = {};
    char buffer[2048]; 

    string mock = "\"1\" \"Abobrinha\", \"Abacaxi\" | \"3\" \"Geraldo\" \"1\", \"Tati\" \"2\" | \"4\" \"1\", \"3\" | \"2\" \"2\", \"3\"";

    cout << "--- Cliente Inicializado ---" << endl;
    cout << "Dica: Digite 'MOCK' para enviar a string de teste." << endl;
    cout << "Digite 'SAIR' para encerrar o programa." << endl;

    sockfd = socket(AF_UNIX, SOCK_STREAM, 0);   
    if (sockfd < 0) {
        perror("Falha em criar o socket");
        return 1;
    }
    remote.sun_family = AF_UNIX;
        strncpy(remote.sun_path, PATH, sizeof(remote.sun_path) - 1);
        len = strlen(remote.sun_path) + sizeof(remote.sun_family);
        
        if (connect(sockfd, (struct sockaddr *)&remote, len) < 0) {
            perror("Falha em conectar no servidor (O servidor esta rodando?)");
            close(sockfd);
            return 1;
        }

    while (true) {

        cout << "Digite o Comando a ser enviado: " << endl;
        cin.getline(buffer, sizeof(buffer));

        string comandoUsuario(buffer);

        if (comandoUsuario == "SAIR") {
            close(sockfd);
            break;
        }

        if (comandoUsuario == "MOCK") {
            strcpy(buffer, mock.c_str());
            cout << "Enviando Mock: " << buffer << endl;
        }

        if (write(sockfd, buffer, strlen(buffer) + 1) < 0) {
            perror("Falha em escrever no socket");
            close(sockfd);
            return 1;
        }

        char resposta[1024] = {};
        if (read(sockfd, resposta, sizeof(resposta)) < 0) {
            perror("Falha em ler do socket");
            close(sockfd);
            return 1;
        }

        cout << "Resposta do Servidor: " << resposta << endl;
    }

    close(sockfd);

    return 0;
}