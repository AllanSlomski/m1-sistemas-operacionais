#include <iostream>
#include <cstdlib>
#include <vector>
#include <thread>
#include <mutex>
#include "banco.hpp"

using namespace std;

vector<Registro> bd;

mutex mtx;

void inserirRegistros (int id, string nome) {
    Registro novoRegistro = {id, nome};

    mtx.lock();

    bd.push_back(novoRegistro);

    cout << "Thread " << this_thread::get_id() << " inseriu " << id << " " << nome << " no banco de dados" << endl;

    mtx.unlock();
}

void deletarRegistros (int id) {
    mtx.lock();

    this_thread::sleep_for(200ms);

    for (auto it = bd.begin(); it != bd.end();) {
        if (it->id == id) {
            cout << "Thread " << this_thread::get_id() << " deletou " << it->id << " " << it->nome << " do banco de dados" << endl;
            bd.erase(it);
        } else {
            it++;
        }
    }

    mtx.unlock();
}

int main() {
    cout << "Servidor iniciado!" << endl;
    thread t1(inserirRegistros, 1, "Joao");
    thread t2(inserirRegistros, 2, "Maria");
    thread t3(inserirRegistros, 3, "Pedro");
    thread t4(inserirRegistros, 4, "Gabriel");
    thread t5(deletarRegistros, 3);
    thread t6(deletarRegistros, 1);

    t1.join();
    t2.join();
    t3.join();
    t4.join();
    t5.join();
    t6.join();

    for (auto& registro : bd) {
        cout << "ID: " << registro.id << "Nome: " << registro.nome << endl;
    }
    return 0;
};
