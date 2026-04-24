#include <iostream>
#include <cstdlib>
#include <vector>
#include <thread>
#include <mutex>
#include "banco.hpp"

#define PATH "/tmp/pipe_bd"

using namespace std;

int main() {
    mkfifo(PATH, 0666);

    char mensagem[256];

    cout << "Comandos: INSERT <id> <nome>, DELETE <id>, SELECT <id>, UPDATE <id> <novo nome>" << endl;

    
}