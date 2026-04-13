#include <iostream>
#include <cstdlib>
#include <vector>
#include <thread>
#include <mutex>
#include "banco.hpp"

using namespace std;

vector<Registro> bd;

int main() {
    mutex mtx;
    cout << "Servidor iniciado!" << endl;
    return 0;
};
