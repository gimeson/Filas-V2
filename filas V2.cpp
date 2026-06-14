#include <iostream>
#include <queue>
#include <list>
#include <string>

using namespace std;

struct Guiche {
    int id;
    queue<int> senhasAtendidas;
};

int main() {
    queue<int> *senhasGeradas = new queue<int>();
    list<Guiche*> *guiches = new list<Guiche*>();
    int contadorSenhas = 0;
    int totalAtendidas = 0;
    int opcao;

    do {
        cout << "\n=== Sistema de Atendimento 2.0 ===\n";
        cout << "Senhas aguardando: " << senhasGeradas->size() << endl;
        cout << "Guichês abertos: " << guiches->size() << endl;
        cout << "Selecione uma opção:\n";
        cout << "0. Sair\n";
        cout << "1. Gerar senha\n";
        cout << "2. Abrir guichê\n";
        cout << "3. Realizar atendimento\n";
        cout << "4. Listar senhas atendidas\n";
        cout << "Opção: ";
        cin >> opcao;

        switch(opcao) {
            case 1: {
                contadorSenhas++;
                senhasGeradas->push(contadorSenhas);
                cout << "Senha " << contadorSenhas << " gerada e enfileirada.\n";
                break;
            }
            case 2: {
                int id;
                cout << "Digite o ID do guichê: ";
                cin >> id;
                Guiche *novo = new Guiche();
                novo->id = id;
                guiches->push_back(novo);
                cout << "Guichê " << id << " aberto.\n";
                break;
            }
            case 3: {
                if (senhasGeradas->empty()) {
                    cout << "Não há senhas aguardando.\n";
                    break;
                }
                int id;
                cout << "Digite o ID do guichê: ";
                cin >> id;
                bool encontrado = false;
                for (Guiche* g : *guiches) {
                    if (g->id == id) {
                        int senha = senhasGeradas->front();
                        senhasGeradas->pop();
                        g->senhasAtendidas.push(senha);
                        totalAtendidas++;
                        cout << "Guichê " << id << " atendeu a senha " << senha << ".\n";
                        encontrado = true;
                        break;
                    }
                }
                if (!encontrado) {
                    cout << "Guichê não encontrado.\n";
                }
                break;
            }
            case 4: {
                int id;
                cout << "Digite o ID do guichê: ";
                cin >> id;
                bool encontrado = false;
                for (Guiche* g : *guiches) {
                    if (g->id == id) {
                        cout << "Senhas atendidas pelo guichê " << id << ": ";
                        queue<int> temp = g->senhasAtendidas;
                        while (!temp.empty()) {
                            cout << temp.front() << " ";
                            temp.pop();
                        }
                        cout << endl;
                        encontrado = true;
                        break;
                    }
                }
                if (!encontrado) {
                    cout << "Guichê não encontrado.\n";
                }
                break;
            }
            case 0: {
                if (!senhasGeradas->empty()) {
                    cout << "Ainda existem senhas aguardando. Não é possível sair.\n";
                    opcao = -1; // força continuar
                } else {
                    cout << "Encerrando sistema. Total de senhas atendidas: " << totalAtendidas << endl;
                }
                break;
            }
            default:
                cout << "Opção inválida.\n";
        }
    } while(opcao != 0 || !senhasGeradas->empty());

    // Liberação de memória
    for (Guiche* g : *guiches) {
        delete g;
    }
    delete guiches;
    delete senhasGeradas;

    return 0;
}
