#include <iostream>
#include <cstdlib>
#include <vector>
#include <thread>
#include <mutex>
#include <sstream>
#include <algorithm>
#include <cctype>

#include <iterator>

#include <sys/types.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

using namespace std;

struct Registro {
  int id;
  string nome;
};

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


static inline void trim(string &s) {
    while (!s.empty() && isspace(static_cast<unsigned char>(s.front()))) {
        s.erase(s.begin());
    }
    while (!s.empty() && isspace(static_cast<unsigned char>(s.back()))) {
        s.pop_back();
    }
}

void processarBuffer(const char *buffer) {
    if (!buffer) return;

    string data(buffer);

    data.erase(remove(data.begin(), data.end(), '"'), data.end());

    stringstream ss(data);
    string segmento;

    static int proximoId = 1;

    vector<thread> workers;

    while (getline(ss, segmento, '|')) {
        trim(segmento);
        if (segmento.empty()) continue;

        replace(segmento.begin(), segmento.end(), ',', ' ');

        stringstream segStream(segmento);

        int op;
        if (!(segStream >> op)) {
            cout << "Nao foi possivel ler operacao em segmento: " << segmento << endl;
            continue;
        }

        if (op == 1) { //create
            string nome;
            while (segStream >> nome) {
                trim(nome);
                if (nome.empty()) continue;
                int id = proximoId++;

                workers.emplace_back(thread(inserirRegistros, id, nome));
            }

        } else if (op == 2) { // select/read
            int id;
            while (segStream >> id) {
                workers.emplace_back(thread(procurarRegistros, id));
            }

        } else if (op == 3) { // update
            string nome;
            int id;
            while (segStream >> nome >> id) {
                trim(nome);
                workers.emplace_back(thread(alterarRegistros, id, nome));
            }

        } else if (op == 4) { // delete
            int id;
            while (segStream >> id) {
                workers.emplace_back(thread(deletarRegistros, id));
            }

        } else {
            cout << "Operacao desconhecida: " << op << endl;
        }
    }

    // espera todas as threads terminarem
    for (auto &t : workers) {
        if (t.joinable()) {
            t.join();
        }
    }
}
