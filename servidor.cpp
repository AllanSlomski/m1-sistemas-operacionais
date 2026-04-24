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
    this_thread::sleep_for(200ms);
    
    mtx.lock();

    bool encontrado = false;

    for (auto it = bd.begin(); it != bd.end(); it++) {
        if (it->id == id) {
            cout << "Thread " << this_thread::get_id() << " deletou " << it->id << " " << it->nome << " do banco de dados" << endl;
            it = bd.erase(it);
            encontrado = true;
            break;
        } 
    }

    if (!encontrado) {
        cout << "Thread " << this_thread::get_id() << " não encontrou registro para deletar" << endl;
    }

    mtx.unlock();
}

void procurarRegistros (int id) {
    this_thread::sleep_for(200ms);
    
    mtx.lock();

    bool encontrado = false;

    for (auto it = bd.begin(); it != bd.end(); it++) {
        if (it->id == id) {
            cout << "Thread " << this_thread::get_id() << " consultou o registro: " 
            << it->id << " " << it->nome << " no banco de dados" << endl;
            encontrado = true;
            break;
        }
    }

    if (!encontrado) {
        cout << "Thread " << this_thread::get_id() << " não encontrou o registro" << endl;
    }

    mtx.unlock();
}

void alterarRegistros (int id, string nome) {
    this_thread::sleep_for(200ms);
    
    mtx.lock();

    bool encontrado = false;

    for (auto it = bd.begin(); it != bd.end(); it++) {
        if (it->id == id) {
            cout << "Thread " << this_thread::get_id() << " alterou o registro: " 
            << it->id << " " << it->nome << " para " << id << " " << nome << endl;
            it->nome = nome;
            encontrado = true;
            break;
        }
    }

    if (!encontrado) {
        cout << "Thread " << this_thread::get_id() << " não encontrou registro para alterar" << endl;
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
    thread t7(procurarRegistros, 2);
    thread t8(deletarRegistros, 5);
    thread t9(alterarRegistros, 2, "Mariana");
    

    t1.join();
    t2.join();
    t3.join();
    t4.join();
    t5.join();
    t6.join();
    t7.join();
    t8.join();
    t9.join();
    

    for (auto& registro : bd) {
        cout << "ID: " << registro.id << " Nome: " << registro.nome << endl;
    }
    return 0;
};
