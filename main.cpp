#include <iostream>
using namespace std;

// Estrutura para armazenar a data de nascimento
struct DataNasc {
    int mes;
    int ano;
};

// Estrutura para armazenar os dados de cada animal
struct Animal {
    int codigo;
    double litrosDeLeitePorSemana;
    double ingestaoDeAlimento;
    DataNasc nasc;
    char abate;
};

// Função para ler os dados dos animais
void lerBaseDeDados(Animal animais[], int& n) {
    cout << "Digite o numero de animais (max 2000): ";
    cin >> n;
    if (n > 2000 || n < 1) {
        cout << "Numero invalido! Deve ser entre 1 e 2000." << endl;
        n = 0;
        return;
    }

    for (int i = 0; i < n; i++) {
        cout << "\nAnimal " << i + 1 << ":" << endl;
        cout << "Codigo: ";
        cin >> animais[i].codigo;
        cout << "Litros de leite por semana: ";
        cin >> animais[i].litrosDeLeitePorSemana;
        cout << "Ingestao de alimento por semana (kg): ";
        cin >> animais[i].ingestaoDeAlimento;
        cout << "Mes de nascimento (1-12): ";
        cin >> animais[i].nasc.mes;
        cout << "Ano de nascimento: ";
        cin >> animais[i].nasc.ano;
        animais[i].abate = 'N'; // Inicializa como não abate
    }
}

// Função para calcular a idade do animal em anos
int calcularIdade(int mesAtual, int anoAtual, int mesNasc, int anoNasc) {
    int idade = anoAtual - anoNasc;
    if (mesAtual < mesNasc) {
        idade--; // Ajusta se o aniversário ainda não ocorreu
    }
    return idade;
}

// Função para processar o campo de abate e gerar relatórios
void processarAbate(Animal animais[], int n) {
    int mesAtual, anoAtual;
    cout << "Digite o mes atual (1-12): ";
    cin >> mesAtual;
    cout << "Digite o ano atual: ";
    cin >> anoAtual;

    double totalLeite = 0.0;
    double totalAlimento = 0.0;

    for (int i = 0; i < n; i++) {
        // Calcula a idade
        int idade = calcularIdade(mesAtual, anoAtual, animais[i].nasc.mes, animais[i].nasc.ano);

        // Aplica as regras de abate
        if (idade > 5 ||
            animais[i].litrosDeLeitePorSemana < 40 ||
            (animais[i].litrosDeLeitePorSemana <= 70 && animais[i].ingestaoDeAlimento > 50)) {
            animais[i].abate = 'S';
        } else {
            animais[i].abate = 'N';
        }

        // Soma para relatórios
        totalLeite += animais[i].litrosDeLeitePorSemana;
        totalAlimento += animais[i].ingestaoDeAlimento;
    }

    // Exibe relatórios
    cout << "\nRelatorio de Producao:" << endl;
    cout << "Producao total de leite: " << totalLeite << " L/semana" << endl;
    cout << "Consumo total de alimento: " << totalAlimento << " kg/semana" << endl;
}

// Função para contar animais que irão para abate
void relatorioAbate(Animal animais[], int n) {
    int contAbate = 0;
    for (int i = 0; i < n; i++) {
        if (animais[i].abate == 'S') {
            contAbate++;
        }
    }
    cout << "\nQuantidade de animais que irao para abate: " << contAbate << endl;
}

// Função principal com o menu
int main() {
    Animal animais[2000]; // Array para até 2000 animais
    int n = 0; // Número de animais
    int opcao;

    do {
        cout << "\n=== Menu ===" << endl;
        cout << "1. Ler base de dados" << endl;
        cout << "2. Processar/Preencher campo de abate" << endl;
        cout << "3. Relatorio: Quantidade de animais para abate" << endl;
        cout << "4. Sair" << endl;
        cout << "Escolha uma opcao: ";
        cin >> opcao;

        switch (opcao) {
        case 1:
            lerBaseDeDados(animais, n);
            break;
        case 2:
            if (n == 0) {
                cout << "Base de dados vazia! Leia os dados primeiro." << endl;
            } else {
                processarAbate(animais, n);
            }
            break;
        case 3:
            if (n == 0) {
                cout << "Base de dados vazia! Leia os dados primeiro." << endl;
            } else {
                relatorioAbate(animais, n);
            }
            break;
        case 4:
            cout << "Saindo..." << endl;
            break;
        default:
            cout << "Opcao invalida!" << endl;
        }
    } while (opcao != 4);

    return 0;
}
