#ifndef CONTA_H
#define CONTA_H

#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <sstream>
#include <chrono>
#include <ctime>

using namespace std;

// ==================================================
// ESTRUTURA PARA REGISTRO DE TRANSACOES
// ==================================================
struct Transacao {
    string dataHora;
    string tipo;      // Ex: "DEPOSITO", "SAQUE", "RENDIMENTO_JUROS"
    double valor;
    string descricao;
    double saldoApos;

    string toString() const;
};

// ==================================================
// 1. CLASSE PRINCIPAL (BASE ABSTRATA): CONTA
// ==================================================
class Conta {
protected:
    // ENCAPSULAMENTO:
    // Atributos protected podem ser acessados dentro da propria classe Conta
    // e diretamente por suas classes derivadas (ContaCorrente e ContaPoupanca).
    string numero;
    string titular;
    double saldo;
    vector<Transacao> historico;

    // Metodo auxiliar para registrar movimentacoes no historico
    void registrarTransacao(string tipo, double valor, string descricao);
    
    // Funcao auxiliar para carimbo de data e hora do sistema
    static string obterDataHoraAtual();

public:
    // CONSTRUTOR
    Conta(string n, string t, double s = 0.0);

    // DESTRUTOR VIRTUAL
    virtual ~Conta() {
    }

    // METODOS GET:
    // Permitem consultar os atributos protegidos fora da classe.
    string getNumero() const;
    string getTitular() const;
    double getSaldo() const;

    // METODO PARA DEPOSITAR DINHEIRO:
    // Implementacao comum herdada por todas as contas.
    void depositar(double valor);

    // METODO PARA CONSULTAR O SALDO
    double consultarSaldo() const;

    // METODO PARA EXIBIR HISTORICO DE TRANSACOES:
    void exibirHistorico() const;

    // POLIMORFISMO
    virtual bool sacar(double valor) = 0;

    // METODO PARA EXIBIR OS DADOS:
    virtual void exibirDados() const;
};

// ==================================================
// 2. CLASSE DERIVADA: CONTA CORRENTE
// ==================================================
// HERANCA:
// ContaCorrente herda publicamente de Conta.
class ContaCorrente : public Conta {
private:
    // Atributo especifico do cheque especial
    double limiteChequeEspecial;

public:
    // CONSTRUTOR:
    // Conta(n, t, s) inicializa a parte herdada da classe base.
    ContaCorrente(string n, string t, double s, double l);

    double getLimiteChequeEspecial() const;
    void setLimiteChequeEspecial(double novoLimite);

    // POLIMORFISMO:
    // Implementacao especifica do saque utilizando o cheque especial.
    bool sacar(double valor) override;

    // SOBRESCRITA DO METODO EXIBIRDADOS:
    // Reaproveita a exibicao da classe base Conta e adiciona os dados de cheque especial.
    void exibirDados() const override;
};

// ==================================================
// 3. CLASSE DERIVADA: CONTA POUPANCA
// ==================================================
// HERANCA:
// ContaPoupanca herda publicamente de Conta.
class ContaPoupanca : public Conta {
private:
    // Atributo especifico de rendimento da poupanca
    double taxaJuros; // Percentual de rendimento mensal (ex: 0.5 para 0.5%)

public:
    // CONSTRUTOR:
    // Conta(n, t, s) inicializa a parte herdada da classe base.
    ContaPoupanca(string n, string t, double s, double tj);

    double getTaxaJuros() const;
    void setTaxaJuros(double novaTaxa);

    // METODO ESPECIFICO DA POUPANCA:
    // Aplica a taxa de juros sobre o saldo positivo da poupanca.
    void aplicarJuros();

    // POLIMORFISMO:
    // Implementacao especifica do saque limitado estritamente ao saldo proprio.
    bool sacar(double valor) override;

    // SOBRESCRITA DO METODO EXIBIRDADOS:
    // Reaproveita a exibicao da classe base Conta e adiciona a taxa de juros.
    void exibirDados() const override;
};

#endif // CONTA_H
