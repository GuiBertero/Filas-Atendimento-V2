#include <iostream>
#include <string>
#include <sstream>

using namespace std;

struct NoSenha {
    int senha;
    NoSenha* proximo;
};

struct Fila {
    NoSenha* inicio;
    NoSenha* fim;
    int tamanho;
};

void fpInicializar(Fila &f) {
    f.inicio = NULL;
    f.fim = NULL;
    f.tamanho = 0;
}

bool fpVazia(Fila &f) {
    return f.inicio == NULL;
}

void fpEnfileirar(Fila &f, int valor) {
    NoSenha* novo = new NoSenha;

    novo->senha = valor;
    novo->proximo = NULL;

    if (fpVazia(f)) {
        f.inicio = novo;
        f.fim = novo;
    }
    else {
        f.fim->proximo = novo;
        f.fim = novo;
    }

    f.tamanho++;
}

int fpDesenfileirar(Fila &f) {
    NoSenha* aux = f.inicio;

    int valor = aux->senha;

    f.inicio = f.inicio->proximo;

    if (f.inicio == NULL)
        f.fim = NULL;

    delete aux;

    f.tamanho--;

    return valor;
}

void fpListar(Fila &f) {

    NoSenha* aux = f.inicio;

    while (aux != NULL) {
        cout << "Senha S";

        if (aux->senha < 10)
            cout << "00";
        else if (aux->senha < 100)
            cout << "0";

        cout << aux->senha << endl;

        aux = aux->proximo;
    }
}

struct Guiche {
    int id;
    Fila senhasAtendidas;
    Guiche* proximo;
};

struct ListaGuiches {
    Guiche* inicio;
    int quantidade;
};

void lgInicializar(ListaGuiches &l) {
    l.inicio = NULL;
    l.quantidade = 0;
}

Guiche* lgBuscar(ListaGuiches &l, int id) {

    Guiche* aux = l.inicio;

    while (aux != NULL) {

        if (aux->id == id)
            return aux;

        aux = aux->proximo;
    }

    return NULL;
}

bool lgInserir(ListaGuiches &l, int id) {

    if (lgBuscar(l, id) != NULL)
        return false;

    Guiche* novo = new Guiche;

    novo->id = id;
    novo->proximo = NULL;

    fpInicializar(novo->senhasAtendidas);

    if (l.inicio == NULL) {
        l.inicio = novo;
    }
    else {

        Guiche* aux = l.inicio;

        while (aux->proximo != NULL)
            aux = aux->proximo;

        aux->proximo = novo;
    }

    l.quantidade++;

    return true;
}

string formatarSenha(int n) {

    ostringstream oss;

    oss << n;

    string s = oss.str();

    while (s.size() < 3)
        s = "0" + s;

    return "S" + s;
}

void separador() {
    cout << "========================================" << endl;
}

int main() {

    Fila senhasGeradas;
    fpInicializar(senhasGeradas);

    ListaGuiches guiches;
    lgInicializar(guiches);

    int contadorSenhas = 0;
    int totalAtendidas = 0;
    int opcao = -1;

    separador();
    cout << "      SISTEMA DE ATENDIMENTO 2.0" << endl;
    separador();

    do {

        cout << endl;
        cout << "Senhas aguardando: "
             << senhasGeradas.tamanho << endl;

        cout << "Guiches abertos: "
             << guiches.quantidade << endl;

        cout << endl;
        cout << "[1] Gerar senha" << endl;
        cout << "[2] Abrir guiche" << endl;
        cout << "[3] Realizar atendimento" << endl;
        cout << "[4] Listar senhas atendidas" << endl;
        cout << "[0] Sair" << endl;

        cout << endl;
        cout << "Opcao: ";
        cin >> opcao;

        switch(opcao) {

            case 1: {

                contadorSenhas++;

                fpEnfileirar(
                    senhasGeradas,
                    contadorSenhas
                );

                cout << endl;
                cout << "Senha "
                     << formatarSenha(contadorSenhas)
                     << " gerada."
                     << endl;

                break;
            }

            case 2: {

                int id;

                cout << endl;
                cout << "Id do guiche: ";
                cin >> id;

                if (lgInserir(guiches, id)) {

                    cout << "Guiche "
                         << id
                         << " aberto."
                         << endl;
                }
                else {

                    cout << "Guiche ja existe."
                         << endl;
                }

                break;
            }

            case 3: {

                if (fpVazia(senhasGeradas)) {

                    cout << endl;
                    cout << "Nao existem senhas aguardando."
                         << endl;

                    break;
                }

                int id;

                cout << endl;
                cout << "Id do guiche: ";
                cin >> id;

                Guiche* g =
                    lgBuscar(guiches, id);

                if (g == NULL) {

                    cout << "Guiche nao encontrado."
                         << endl;

                    break;
                }

                int senhaAtual =
                    fpDesenfileirar(
                        senhasGeradas
                    );

                fpEnfileirar(
                    g->senhasAtendidas,
                    senhaAtual
                );

                totalAtendidas++;

                cout << endl;
                cout << "Guiche "
                     << id
                     << " atendeu "
                     << formatarSenha(senhaAtual)
                     << endl;

                break;
            }

            case 4: {

                int id;

                cout << endl;
                cout << "Id do guiche: ";
                cin >> id;

                Guiche* g =
                    lgBuscar(guiches, id);

                if (g == NULL) {

                    cout << "Guiche nao encontrado."
                         << endl;

                    break;
                }

                cout << endl;
                cout << "Senhas atendidas pelo guiche "
                     << id
                     << ":" << endl;

                if (fpVazia(g->senhasAtendidas)) {

                    cout << "Nenhuma senha atendida."
                         << endl;
                }
                else {

                    fpListar(
                        g->senhasAtendidas
                    );
                }

                break;
            }

            case 0: {

                if (!fpVazia(senhasGeradas)) {

                    cout << endl;
                    cout << "Ainda existem "
                         << senhasGeradas.tamanho
                         << " senha(s) aguardando atendimento."
                         << endl;

                    opcao = -1;
                }

                break;
            }

            default: {

                if (opcao != -1) {

                    cout << endl;
                    cout << "Opcao invalida!"
                         << endl;
                }
            }
        }

        separador();

    } while (opcao != 0);

    cout << endl;
    cout << "SISTEMA ENCERRADO" << endl;

    cout << "Total de senhas atendidas: "
         << totalAtendidas
         << endl;

    separador();

    return 0;
}
