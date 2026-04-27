#include <iostream>
#include <cstdlib>
#include <vector>
#include <thread>
#include <mutex>
#include <string>
#include "banco.hpp"
#include <algorithm>
#include <cctype>

#include <iterator>

#include <sys/types.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

using namespace std;

#define PATH "/tmp/pipe_bd"

int main() {
    
    int sockfd, newsockfd;
    socklen_t len;
    struct sockaddr_un local, remote = {};
    char buffer[1024] = {};

    sockfd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Falha em criar o pipe");
        return 1;
    }

    local.sun_family = AF_UNIX;
    strncpy(local.sun_path, PATH, sizeof(local.sun_path) - 1);
    unlink(local.sun_path);
    len = strlen(local.sun_path) + sizeof(local.sun_family);
    if (bind(sockfd, (struct sockaddr *)&local, len) < 0) {
        perror("Falha em capturar o socket");
        close(sockfd);
        return 1;
    }

    if (listen(sockfd, 5) < 0) {
        perror("Falha em escutar o socket");
        close(sockfd);
        return 1;
    }

    cout << "Servidor ouvindo em " << PATH << endl;

    while(true) {
        len = sizeof(remote);
        
        newsockfd = accept(sockfd, (struct sockaddr *)&remote, &len);
        if (newsockfd < 0) {
            perror("Falha em aceitar conexão");
            continue;
        }

        cout << "Cliente conectado" << endl;

        while(true) {            
            int bytesLidos = read(newsockfd, buffer, sizeof(buffer));
            
            if (bytesLidos < 0) {
                perror("Falha em ler do socket");
                break; 
            } else if (bytesLidos == 0) {
                cout << "Cliente desconectou." << endl;
                break; 
            }

            cout << "Dado recebido: " << buffer << endl;
            processarBuffer(buffer);

            if (write(newsockfd, buffer, strlen(buffer) + 1) < 0) {
                perror("Falha em escrever no socket");
                break;
            }

            for (auto& reg : bd) {
                cout << reg.id << " " << reg.nome << endl;
            }

            cout << "Dado enviado de volta para o cliente" << endl;

        }

        close(newsockfd);
    }

    close(sockfd);

    /*const char *bufferMock =
        "\"1\" \"Abobrinha\", \"Abacaxi\" | "
        "\"3\" \"Geraldo\" \"1\", \"Tati\" \"2\" | "
        "\"4\" \"1\", \"3\" | "
        "\"2\" \"2\", \"3\"";

    cout << "=== Buffer de teste ===" << endl;
    cout << bufferMock << endl << endl;

    cout << "=== Processando buffer (threads criadas dentro de processarBuffer) ===" << endl;
    processarBuffer(bufferMock);

    cout << endl << "=== Estado final do banco (bd) ===" << endl;
    {
        lock_guard<mutex> lock(mtx);
        for (const auto &r : bd) {
            cout << "Registro: id=" << r.id << " nome=" << r.nome << endl;
        }
    } */


    return 0;
};
