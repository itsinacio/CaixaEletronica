#include "Conta.h"
#include <cmath>

using namespace std;
using namespace chrono;

// ==================================================
// IMPLEMENTACAO DA ESTRUTURA TRANSACAO
// ==================================================

string Transacao::toString() const {
    ostringstream oss;
    oss << "[" << dataHora << "] " << tipo << ": R$ "
        << fixed << setprecision(2) << valor;
    
    if (!descricao.empty()) {
        oss << " (" << descricao << ")";
    }
    
    oss << " | Saldo apos operacao: R$ " << fixed << setprecision(2) << saldoApos;
    return oss.str();
}

// ==================================================
// 1. CLASSE PRINCIPAL: CONTA
// ==================================================

// CONSTRUTOR:
// Recebe os parametros e inicializa os atributos da conta.
Conta::Conta(string n, string t, double s) {
    numero = n;
    titular = t;
    saldo = (s >= 0.0) ? s : 0.0;
    
    // Registra a abertura no historico
    if (saldo > 0.0) {
        registrarTransacao("ABERTURA", saldo, "Abertura com saldo inicial");
    } else {
        registrarTransacao("ABERTURA", 0.0, "Abertura sem saldo inicial");
    }
}

// METODOS GET:
string Conta::getNumero() const {
    return numero;
}

string Conta::getTitular() const {
    return titular;
}

double Conta::getSaldo() const {
    return saldo;
}

double Conta::consultarSaldo() const {
    return saldo;
}

string Conta::obterDataHoraAtual() {
    auto agora = system_clock::now();
    time_t tempo = system_clock::to_time_t(agora);
    tm tmBuffer;

#if defined(_WIN32)
    localtime_s(&tmBuffer, &tempo);
#else
    localtime_r(&tempo, &tmBuffer);
#endif

    char buffer[32];
    strftime(buffer, sizeof(buffer), "%d/%m/%Y %H:%M:%S", &tmBuffer);
    return string(buffer);
}

void Conta::registrarTransacao(string tipo, double valor, string descricao) {
    Transacao t;
    t.dataHora = obterDataHoraAtual();
    t.tipo = tipo;
    t.valor = valor;
    t.descricao = descricao;
    t.saldoApos = saldo;
    historico.push_back(t);
}

// METODO DEPOSITAR:
// Permite somar valores ao saldo se o valor for positivo.
void Conta::depositar(double valor) {
    if (valor > 0.0) {
        saldo = saldo + valor;
        registrarTransacao("DEPOSITO", valor, "Deposito em conta");

        cout << "[SUCESSO] Deposito de R$ " << fixed << setprecision(2)
             << valor << " realizado com sucesso na conta " << numero << "!" << endl;
        cout << "Novo saldo: R$ " << saldo << endl;
    } else {
        cout << "[ERRO] Valor invalido! O deposito deve ser maior que zero." << endl;
    }
}

// METODO PARA EXIBIR DADOS:
// Implementacao base com informacoes comuns a todas as contas.
void Conta::exibirDados() const {
    cout << "Numero da Conta: " << numero << endl;
    cout << "Titular: " << titular << endl;
    cout << "Saldo: R$ " << fixed << setprecision(2) << saldo << endl;
}

// METODO PARA EXIBIR O HISTORICO:
void Conta::exibirHistorico() const {
    cout << "\n======================================================================" << endl;
    cout << " HISTORICO DE TRANSACOES - CONTA: " << numero << " | TITULAR: " << titular << endl;
    cout << "======================================================================" << endl;

    if (historico.empty()) {
        cout << " Nenhuma transacao registrada nesta conta." << endl;
    } else {
        for (size_t i = 0; i < historico.size(); i++) {
            cout << " " << (i + 1) << ". " << historico[i].toString() << endl;
        }
    }

    cout << "======================================================================" << endl;
}

// ==================================================
// 2. CLASSE DERIVADA: CONTA CORRENTE
// ==================================================

// CONSTRUTOR:
// Chama o construtor da classe base Conta e inicializa o limite do cheque especial.
ContaCorrente::ContaCorrente(string n, string t, double s, double l)
    : Conta(n, t, s) {
    limiteChequeEspecial = (l >= 0.0) ? l : 0.0;
}

double ContaCorrente::getLimiteChequeEspecial() const {
    return limiteChequeEspecial;
}

void ContaCorrente::setLimiteChequeEspecial(double novoLimite) {
    if (novoLimite >= 0.0) {
        limiteChequeEspecial = novoLimite;
    }
}

// POLIMORFISMO:
// A Conta Corrente permite sacar utilizando o saldo mais o limite de cheque especial.
bool ContaCorrente::sacar(double valor) {
    if (valor <= 0.0) {
        cout << "[ERRO] Valor de saque invalido! Digite um valor positivo." << endl;
        return false;
    }

    double totalDisponivel = saldo + limiteChequeEspecial;

    if (valor > totalDisponivel) {
        cout << "[ERRO] Saque nao autorizado: Saldo e limite insuficientes!" << endl;
        cout << "       Saldo proprio:          R$ " << fixed << setprecision(2) << saldo << endl;
        cout << "       Limite cheque especial: R$ " << limiteChequeEspecial << endl;
        cout << "       Total disponivel:       R$ " << totalDisponivel << endl;
        return false;
    }

    saldo = saldo - valor;

    string detalhe;
    if (saldo < 0.0) {
        ostringstream oss;
        oss << "Saque com uso de Cheque Especial (R$ " 
            << fixed << setprecision(2) << abs(saldo) << " em uso)";
        detalhe = oss.str();
    } else {
        detalhe = "Saque realizado dentro do saldo proprio";
    }

    registrarTransacao("SAQUE", valor, detalhe);

    cout << "[SUCESSO] Saque de R$ " << fixed << setprecision(2) 
         << valor << " realizado com sucesso da Conta Corrente " << numero << "!" << endl;
    cout << "          Saldo atual: R$ " << saldo;
    if (saldo < 0.0) {
        cout << " (Atencao: Em cheque especial!)";
    }
    cout << endl;

    return true;
}

// SOBRESCRITA DO METODO EXIBIRDADOS:
// Reaproveita a exibicao da classe base Conta chamando Conta::exibirDados().
void ContaCorrente::exibirDados() const {
    cout << "\n----- CONTA CORRENTE -----" << endl;
    Conta::exibirDados(); // Chamada do metodo da classe base
    cout << "Limite Cheque Especial: R$ " << fixed << setprecision(2) << limiteChequeEspecial << endl;

    double totalDisponivel = saldo + limiteChequeEspecial;
    if (totalDisponivel < 0.0) totalDisponivel = 0.0;

    cout << "Total Disponivel p/ Uso: R$ " << totalDisponivel << endl;

    if (saldo < 0.0) {
        cout << "[ALERTA] Cheque especial em uso: R$ " << abs(saldo) << endl;
    }
    cout << "--------------------------" << endl;
}

// ==================================================
// 3. CLASSE DERIVADA: CONTA POUPANCA
// ==================================================

// CONSTRUTOR:
// Chama o construtor da classe base Conta e inicializa a taxa de juros.
ContaPoupanca::ContaPoupanca(string n, string t, double s, double tj)
    : Conta(n, t, s) {
    taxaJuros = (tj >= 0.0) ? tj : 0.0;
}

double ContaPoupanca::getTaxaJuros() const {
    return taxaJuros;
}

void ContaPoupanca::setTaxaJuros(double novaTaxa) {
    if (novaTaxa >= 0.0) {
        taxaJuros = novaTaxa;
    }
}

// POLIMORFISMO:
// A Conta Poupança permite sacar apenas do saldo disponivel (sem cheque especial).
bool ContaPoupanca::sacar(double valor) {
    if (valor <= 0.0) {
        cout << "[ERRO] Valor de saque invalido! Digite um valor positivo." << endl;
        return false;
    }

    if (valor > saldo) {
        cout << "[ERRO] Saque nao autorizado: Saldo insuficiente!" << endl;
        cout << "       Conta Poupanca nao possui limite de cheque especial." << endl;
        cout << "       Saldo disponivel: R$ " << fixed << setprecision(2) << saldo << endl;
        return false;
    }

    saldo = saldo - valor;
    registrarTransacao("SAQUE", valor, "Saque em conta poupanca");

    cout << "[SUCESSO] Saque de R$ " << fixed << setprecision(2) 
         << valor << " realizado com sucesso da Conta Poupanca " << numero << "!" << endl;
    cout << "          Saldo restante: R$ " << saldo << endl;

    return true;
}

// METODO ESPECIFICO DA POUPANCA:
// Aplica rendimento sobre o saldo positivo.
void ContaPoupanca::aplicarJuros() {
    if (saldo <= 0.0) {
        cout << "[AVISO] Nao foi possivel aplicar juros: saldo zerado ou negativo." << endl;
        return;
    }

    double rendimento = saldo * (taxaJuros / 100.0);
    saldo = saldo + rendimento;

    ostringstream oss;
    oss << "Rendimento mensal de juros (" << fixed << setprecision(2) << taxaJuros << "%)";
    registrarTransacao("RENDIMENTO_JUROS", rendimento, oss.str());

    cout << "[SUCESSO] Juros aplicados com sucesso a Conta Poupanca " << numero << "!" << endl;
    cout << "          Taxa aplicada:     " << fixed << setprecision(2) << taxaJuros << "% ao mes" << endl;
    cout << "          Rendimento gerado: R$ " << rendimento << endl;
    cout << "          Novo saldo:        R$ " << saldo << endl;
}

// SOBRESCRITA DO METODO EXIBIRDADOS:
// Reaproveita a exibicao da classe base Conta chamando Conta::exibirDados().
void ContaPoupanca::exibirDados() const {
    cout << "\n----- CONTA POUPANCA -----" << endl;
    Conta::exibirDados(); // Chamada do metodo da classe base
    cout << "Taxa de Juros: " << fixed << setprecision(2) << taxaJuros << "% ao mes" << endl;
    cout << "--------------------------" << endl;
}
