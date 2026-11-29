#include "Conta.h"
#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <limits>
#include <cstdlib>

using namespace std;

// ==================================================
// FUNCOES UTILITARIAS PARA INTERFACE E LIMPEZA
// ==================================================

void limparTela() {
#if defined(_WIN32) || defined(_WIN64)
    if (system("cls") != 0) {}
#else
    if (system("clear") != 0) {}
#endif
}

void pausarELimpar() {
    cout << "\nPressione ENTER para voltar ao menu principal...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    limparTela();
}

void limparBufferEntrada() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

string lerLinha(string prompt) {
    string entrada;
    while (true) {
        cout << prompt;
        getline(cin, entrada);
        // Remove espacos vazios
        size_t inicio = entrada.find_first_not_of(" \t\r\n");
        if (inicio != string::npos) {
            size_t fim = entrada.find_last_not_of(" \t\r\n");
            return entrada.substr(inicio, fim - inicio + 1);
        }
        cout << "[!] Entrada vazia nao e permitida. Tente novamente." << endl;
    }
}

double lerDouble(string prompt, bool permiteZero = false) {
    double valor;
    while (true) {
        cout << prompt;
        if (cin >> valor) {
            limparBufferEntrada();
            if (valor < 0.0 || (!permiteZero && valor == 0.0)) {
                cout << "[!] O valor deve ser " << (permiteZero ? "maior ou igual a zero." : "estritamente positivo.") << endl;
                continue;
            }
            return valor;
        } else {
            cout << "[!] Entrada invalida. Digite um numero valido." << endl;
            limparBufferEntrada();
        }
    }
}

int lerInteiro(string prompt) {
    int valor;
    while (true) {
        cout << prompt;
        if (cin >> valor) {
            limparBufferEntrada();
            return valor;
        } else {
            cout << "[!] Opcao invalida. Digite um numero inteiro." << endl;
            limparBufferEntrada();
        }
    }
}

// ==================================================
// GERENCIAMENTO POLIMORFICO DE CONTAS
// ==================================================

Conta* buscarConta(const vector<Conta*>& contas, string numero) {
    for (Conta* c : contas) {
        if (c->getNumero() == numero) {
            return c;
        }
    }
    return nullptr;
}

bool existeContaComNumero(const vector<Conta*>& contas, string numero) {
    return buscarConta(contas, numero) != nullptr;
}

void cadastrarContaCorrente(vector<Conta*>& contas) {
    cout << "========================================" << endl;
    cout << "      CADASTRO DE CONTA CORRENTE        " << endl;
    cout << "========================================" << endl;

    string numero = lerLinha("Informe o numero da conta (ex: 1001-X): ");
    if (existeContaComNumero(contas, numero)) {
        cout << "[ERRO] Ja existe uma conta cadastrada com o numero '" << numero << "'." << endl;
        return;
    }

    string titular = lerLinha("Informe o nome do titular: ");
    double saldoInicial = lerDouble("Informe o saldo inicial (R$): ", true);
    double limiteCheque = lerDouble("Informe o limite de cheque especial (R$): ", true);

    // POLIMORFISMO:
    // O ponteiro da classe base Conta* armazena o endereco do objeto ContaCorrente criado com new.
    contas.push_back(new ContaCorrente(numero, titular, saldoInicial, limiteCheque));

    cout << "\n[SUCESSO] Conta Corrente criada com sucesso para " << titular << "!" << endl;
}

void cadastrarContaPoupanca(vector<Conta*>& contas) {
    cout << "========================================" << endl;
    cout << "      CADASTRO DE CONTA POUPANCA        " << endl;
    cout << "========================================" << endl;

    string numero = lerLinha("Informe o numero da conta (ex: 2001-Y): ");
    if (existeContaComNumero(contas, numero)) {
        cout << "[ERRO] Ja existe uma conta cadastrada com o numero '" << numero << "'." << endl;
        return;
    }

    string titular = lerLinha("Informe o nome do titular: ");
    double saldoInicial = lerDouble("Informe o saldo inicial (R$): ", true);
    double taxaJuros = lerDouble("Informe a taxa de juros mensal (ex: 0.5 para 0.5%): ", true);

    // POLIMORFISMO:
    // O ponteiro da classe base Conta* armazena o endereco do objeto ContaPoupanca criado com new.
    contas.push_back(new ContaPoupanca(numero, titular, saldoInicial, taxaJuros));

    cout << "\n[SUCESSO] Conta Poupanca criada com sucesso para " << titular << "!" << endl;
}

void listarContas(const vector<Conta*>& contas) {
    cout << "======================================================================" << endl;
    cout << "                     LISTAGEM GERAL DE CONTAS                         " << endl;
    cout << "======================================================================" << endl;

    if (contas.empty()) {
        cout << " Nenhuma conta cadastrada no sistema." << endl;
    } else {
        cout << left 
             << setw(18) << "Tipo"
             << setw(12) << "Numero"
             << setw(25) << "Titular"
             << setw(18) << "Saldo Atual" << endl;
        cout << "----------------------------------------------------------------------" << endl;

        for (Conta* c : contas) {
            // RTTI (dynamic_cast) para identificar o tipo da conta
            string tipo = "Conta Geral";
            if (dynamic_cast<ContaCorrente*>(c)) {
                tipo = "Conta Corrente";
            } else if (dynamic_cast<ContaPoupanca*>(c)) {
                tipo = "Conta Poupanca";
            }

            ostringstream oss;
            oss << "R$ " << fixed << setprecision(2) << c->consultarSaldo();

            cout << left 
                 << setw(18) << tipo
                 << setw(12) << c->getNumero()
                 << setw(25) << c->getTitular()
                 << setw(18) << oss.str() << endl;
        }
    }
    cout << "======================================================================" << endl;
}

void executarDeposito(vector<Conta*>& contas) {
    cout << "--- OPERACAO: DEPOSITO EM CONTA ---" << endl;
    string numero = lerLinha("Informe o numero da conta para deposito: ");
    Conta* conta = buscarConta(contas, numero);

    if (!conta) {
        cout << "[ERRO] Conta numero '" << numero << "' nao encontrada." << endl;
        return;
    }

    double valor = lerDouble("Informe o valor do deposito (R$): ");
    conta->depositar(valor);
}

void executarSaque(vector<Conta*>& contas) {
    cout << "--- OPERACAO: SAQUE ---" << endl;
    string numero = lerLinha("Informe o numero da conta para saque: ");
    Conta* conta = buscarConta(contas, numero);

    if (!conta) {
        cout << "[ERRO] Conta numero '" << numero << "' nao encontrada." << endl;
        return;
    }

    double valor = lerDouble("Informe o valor do saque (R$): ");

    // POLIMORFISMO EM ACAO:
    // O C++ identifica o tipo real do objeto apontado por conta
    // e executa a versao correspondente do metodo sacar.
    conta->sacar(valor);
}

void consultarDadosConta(const vector<Conta*>& contas) {
    cout << "--- CONSULTA DE CONTA E SALDO ---" << endl;
    string numero = lerLinha("Informe o numero da conta: ");
    Conta* conta = buscarConta(contas, numero);

    if (!conta) {
        cout << "[ERRO] Conta numero '" << numero << "' nao encontrada." << endl;
        return;
    }

    // POLIMORFISMO:
    // Executa a versao correspondente do metodo exibirDados da subclasse concreta
    conta->exibirDados();
}

void executarAplicacaoJuros(vector<Conta*>& contas) {
    cout << "--- OPERACAO: APLICACAO DE JUROS (POUPANCA) ---" << endl;
    string numero = lerLinha("Informe o numero da Conta Poupanca (ou 'TODAS' para aplicar em todas): ");

    if (numero == "TODAS" || numero == "todas") {
        int aplicadas = 0;
        for (Conta* c : contas) {
            // dynamic_cast verifica com seguranca se o ponteiro e do tipo ContaPoupanca
            ContaPoupanca* cp = dynamic_cast<ContaPoupanca*>(c);
            if (cp) {
                cp->aplicarJuros();
                aplicadas++;
            }
        }
        if (aplicadas == 0) {
            cout << "[AVISO] Nenhuma Conta Poupanca cadastrada no sistema." << endl;
        } else {
            cout << "[INFO] Juros aplicados com sucesso em " << aplicadas << " Conta(s) Poupanca." << endl;
        }
        return;
    }

    Conta* conta = buscarConta(contas, numero);
    if (!conta) {
        cout << "[ERRO] Conta numero '" << numero << "' nao encontrada." << endl;
        return;
    }

    // REGRA DO SISTEMA: Juros apenas na Conta Poupanca
    ContaPoupanca* cp = dynamic_cast<ContaPoupanca*>(conta);
    if (!cp) {
        cout << "[ERRO] Operacao recusada!" << endl;
        cout << "       A conta " << numero << " e uma Conta Corrente." << endl;
        cout << "       Aplicacao de juros e uma regra exclusiva de Contas Poupanca." << endl;
        return;
    }

    cp->aplicarJuros();
}

void exibirHistoricoConta(const vector<Conta*>& contas) {
    cout << "--- HISTORICO DE OPERACOES ---" << endl;
    string numero = lerLinha("Informe o numero da conta para consultar o historico: ");
    Conta* conta = buscarConta(contas, numero);

    if (!conta) {
        cout << "[ERRO] Conta numero '" << numero << "' nao encontrada." << endl;
        return;
    }

    conta->exibirHistorico();
}

void inicializarContasExemplo(vector<Conta*>& contas) {
    // Inicializacao com objetos das classes derivadas via ponteiro da classe base Conta
    contas.push_back(new ContaCorrente("1001-A", "Carlos Eduardo", 1000.00, 500.00));
    contas.push_back(new ContaPoupanca("2002-B", "Mariana Beatriz", 2500.00, 0.50));
}

// ==================================================
// 5. FUNCAO PRINCIPAL
// ==================================================
int main() {
    // CONFIGURACAO:
    // Mostra duas casas decimais nos valores monetarios.
    cout << fixed << setprecision(2);

    // ------------------------------------------------
    // POLIMORFISMO
    // ------------------------------------------------
    // Criamos um vetor de ponteiros da classe Conta.
    // Ele pode apontar para objetos das classes derivadas.
    vector<Conta*> contas;

    // Inicializa contas de exemplo para testes rapidos
    inicializarContasExemplo(contas);

    int opcao = -1;

    // Limpa a tela inicial
    limparTela();

    // ------------------------------------------------
    // ESTRUTURA DE REPETICAO DO MENU (DO-WHILE)
    // ------------------------------------------------
    do {
        cout << "========================================================" << endl;
        cout << "               SISTEMA CAIXA ELETRONICO                 " << endl;
        cout << "========================================================" << endl;
        cout << " 1. Cadastrar Conta Corrente" << endl;
        cout << " 2. Cadastrar Conta Poupanca" << endl;
        cout << " 3. Listar Todas as Contas" << endl;
        cout << " 4. Realizar Deposito" << endl;
        cout << " 5. Realizar Saque" << endl;
        cout << " 6. Consultar Saldo e Dados da Conta" << endl;
        cout << " 7. Aplicar Juros na Conta Poupanca" << endl;
        cout << " 8. Exibir Historico de Transacoes" << endl;
        cout << " 0. Sair do Sistema" << endl;
        cout << "========================================================" << endl;

        opcao = lerInteiro("Escolha uma opcao: ");

        switch (opcao) {
            case 1:
                limparTela();
                cadastrarContaCorrente(contas);
                pausarELimpar();
                break;
            case 2:
                limparTela();
                cadastrarContaPoupanca(contas);
                pausarELimpar();
                break;
            case 3:
                limparTela();
                listarContas(contas);
                pausarELimpar();
                break;
            case 4:
                limparTela();
                executarDeposito(contas);
                pausarELimpar();
                break;
            case 5:
                limparTela();
                executarSaque(contas);
                pausarELimpar();
                break;
            case 6:
                limparTela();
                consultarDadosConta(contas);
                pausarELimpar();
                break;
            case 7:
                limparTela();
                executarAplicacaoJuros(contas);
                pausarELimpar();
                break;
            case 8:
                limparTela();
                exibirHistoricoConta(contas);
                pausarELimpar();
                break;
            case 0:
                limparTela();
                cout << "========================================================" << endl;
                cout << " Finalizando o sistema de Caixa Eletronico... Ate logo! " << endl;
                cout << "========================================================" << endl << endl;
                break;
            default:
                cout << "\n[!] Opcao desconhecida. Por favor, tente novamente." << endl;
                pausarELimpar();
                break;
        }

    } while (opcao != 0);

    // ------------------------------------------------
    // LIBERACAO DE MEMORIA
    // ------------------------------------------------
    // Como os objetos foram alocados dinamicamente com new,
    // liberamos a memoria de cada um utilizando delete.
    for (Conta* c : contas) {
        delete c;
    }
    contas.clear();

    return 0;
}
