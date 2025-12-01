#include <iostream>
#include <windows.h>
#include <locale>

using namespace std;

void output(){
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    setlocale(LC_ALL, "pt_BR.UTF-8");
}

void mainMenu(){
    cout << "\n\nMenu principal\n"
         << "\n1. Cadastros"
         << "\n2. Registrar empréstimo"
         << "\n3. Registrar devolução"
         << "\n4. Relatórios"
         << "\n5. Sair\n>> ";
}

void menuCadastros(){
    cout << "\n1. Cadastrar livros"
         << "\n2. Cadastrar alunos"
         << "\n3. Voltar\n>> ";
}

struct Livro {
    long isbn = 0;
    string titulo;
    bool disponivel = true;
};

struct Aluno {
    string matricula;
    string nome;
    string telefone;
};

struct Emprestimo {
    int id = -1;
    string matriculaAluno;
    long isbn;
    string data_saida;
    string data_devolucao;
};

Livro livros[10];
Aluno alunos[10];
Emprestimo emprestimos[20];

int qtdLivros = 0;
int qtdAlunos = 0;
int qtdEmprestimos = 0;

void addLivro(){
    if(qtdLivros >= 10){
        cout << "\nLimite de livros atingido!";
        return;
    }

    cout << "\nDigite o título: ";
    cin.ignore();
    getline(cin, livros[qtdLivros].titulo);

    cout << "Digite o ISBN: ";
    cin >> livros[qtdLivros].isbn;

    livros[qtdLivros].disponivel = true;

    cout << "\nLivro cadastrado com sucesso!\n";
    qtdLivros++;
}

void addAluno(){
    if(qtdAlunos >= 10){
        cout << "\nLimite de alunos atingido!";
        return;
    }

    cout << "\nDigite o nome do aluno: ";
    cin.ignore();
    getline(cin, alunos[qtdAlunos].nome);

    cout << "Digite a matrícula: ";
    getline(cin, alunos[qtdAlunos].matricula);

    cout << "Digite o telefone: ";
    cin >> alunos[qtdAlunos].telefone;

    cout << "\nAluno cadastrado com sucesso!\n";
    qtdAlunos++;
}

bool verificarAluno(string matricula){
    for(int i = 0; i < qtdAlunos; i++){
        if(alunos[i].matricula == matricula){
            return true;
        }
    }
    return false;
}

void emprestimo(){
    if(qtdLivros == 0){
        cout << "\nNenhum livro cadastrado.";
        return;
    }

    string matricula;
    string saida;
    int escolha = 0;

    cout << "\nDigite sua matrícula: ";
    cin >> matricula;

    if(!verificarAluno(matricula)){
        cout << "\nAluno não encontrado!\n";
        return;
    }

    cout << "\nLivros disponíveis:\n";
    for(int i = 0; i < qtdLivros; i++){
        cout << "\n" << i + 1 << ". " << livros[i].titulo
             << " (ISBN: " << livros[i].isbn << ")"
             << (livros[i].disponivel ? " - Disponível" : " - Emprestado");
    }

    cout << "\n\nEscolha um livro: ";
    cin >> escolha;

    if(escolha < 1 || escolha > qtdLivros){
        cout << "\nOpção inválida!";
        return;
    }

    Livro &livroEscolhido = livros[escolha - 1];

    if(!livroEscolhido.disponivel){
        cout << "\nLivro já emprestado!";
        return;
    }

    cout << "Data de saída: ";
    cin >> saida;

    livroEscolhido.disponivel = false;

    emprestimos[qtdEmprestimos].id = qtdEmprestimos;
    emprestimos[qtdEmprestimos].isbn = livroEscolhido.isbn;
    emprestimos[qtdEmprestimos].matriculaAluno = matricula;
    emprestimos[qtdEmprestimos].data_saida = saida;

    qtdEmprestimos++;

    cout << "\nEmpréstimo registrado com sucesso!";
}

void devolucao(){
    if(qtdEmprestimos == 0){
        cout << "\nNenhum empréstimo encontrado!";
        return;
    }

    cout << "\nLivros emprestados:\n";

    for(int i = 0; i < qtdLivros; i++){
        if(!livros[i].disponivel){
            cout << "\n" << i + 1 << ". " << livros[i].titulo
                 << " (ISBN: " << livros[i].isbn << ")";
        }
    }

    int escolha = 0;
    cout << "\n\nEscolha o livro para devolver: ";
    cin >> escolha;

    if(escolha < 1 || escolha > qtdLivros){
        cout << "\nOpção inválida!";
        return;
    }

    if(livros[escolha-1].disponivel){
        cout << "\nEste livro já está devolvido.";
        return;
    }

    string entrada;
    cout << "Data de devolução: ";
    cin >> entrada;

    livros[escolha-1].disponivel = true;

    // Atualiza devolução correspondente
    for(int i = 0; i < qtdEmprestimos; i++){
        if(emprestimos[i].isbn == livros[escolha-1].isbn &&
           emprestimos[i].data_devolucao.empty()){
            emprestimos[i].data_devolucao = entrada;
            break;
        }
    }

    cout << "\nLivro devolvido com sucesso!";
}

void relatorio(){
    cout << "\n\nLivros não devolvidos:\n";

    bool encontrou = false;

    for(int i = 0; i < qtdLivros; i++){
        if(!livros[i].disponivel){
            cout << "\nTítulo: " << livros[i].titulo
                 << "\nISBN: " << livros[i].isbn << "\n";
            encontrou = true;
        }
    }

    if(!encontrou){
        cout << "\nNenhum livro pendente!";
    }
}

int main(){
    output();

    int op = 0;

    while(op != 5){
        mainMenu();
        cin >> op;

        switch(op){
            case 1:{
                int sub = 0;

                while(sub != 3){
                    menuCadastros();
                    cin >> sub;

                    switch(sub){
                        case 1: addLivro(); break;
                        case 2: addAluno(); break;
                    }
                }
                break;
            }

            case 2: emprestimo(); break;
            case 3: devolucao(); break;
            case 4: relatorio(); break;
        }
    }
}
