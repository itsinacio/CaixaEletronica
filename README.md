# Sistema de Caixa Eletrônico em C++ (Programação Orientada a Objetos)

**Nome do aluno:** Inácio Rodrigues Gonçalves 

**Turma:** 2° Semestre de B.C.C

Este projeto consiste na implementação completa de um sistema de **Caixa Eletrônico Bancário** desenvolvido em C++, aplicando os pilares da **Programação Orientada a Objetos (POO)**: classes abstratas, herança, polimorfismo, encapsulamento e gerenciamento de memória.

---

## 🏛️ Estrutura e Arquitetura do Projeto

O projeto foi modularizado em arquivos de cabeçalho (`.h`), implementação (`.cpp`) e o programa principal:

- **`Conta.h`**: Contém a definição da estrutura `Transacao` e a declaração da classe base abstrata `Conta`, bem como de suas classes derivadas `ContaCorrente` e `ContaPoupanca`.
- **`Conta.cpp`**: Contém a implementação da lógica dos métodos de todas as classes, regras de negócio bancárias e geração de histórico.
- **`main.cpp`**: Contém o menu interativo no terminal (`do-while` e `switch`), rotinas de validação de dados de entrada e gerenciamento polimórfico de contas via vetor de ponteiros (`vector<Conta*>`).
- **`Makefile`**: Script de automação para compilação rápida com flags de otimização e rigor de avisos do compilador (`-Wall -Wextra -pedantic`).

---

## 📐 Modelo de Classes e POO

### 1. Classe Abstrata Base: `Conta`
- **Atributos protegidos (`protected`)**:
  - `numero : string` (Identificador único da conta)
  - `titular : string` (Nome do titular)
  - `saldo : double` (Saldo atual em conta)
  - `historico : vector<Transacao>` (Registro detalhado de todas as operações)
- **Métodos**:
  - `depositar(valor : double) : void` — Realiza depósitos válidos e gera histórico.
  - `consultarSaldo() : double` — Retorna o saldo atual.
  - `exibirHistorico() : void` — Exibe relatório cronológico de todas as transações com carimbo de data/hora.
  - `virtual bool sacar(valor : double) = 0` — **Método virtual puro**, obrigando a sobrescrita pelas subclasses concretas e tornando `Conta` uma classe abstrata.
  - `virtual void exibirDados() const` — **Método virtual**, apresenta as informações básicas da conta (reaproveitado pelas subclasses via `Conta::exibirDados()`).
  - `virtual ~Conta() { }` — **Destrutor virtual**, garantindo a desalocação correta de memória ao destruir objetos derivados via ponteiros da base `Conta*`.

### 2. Classe Derivada: `ContaCorrente`
- **Atributos privados (`private`)**:
  - `limiteChequeEspecial : double`
- **Regra de Negócio de Saque**:
  - Permite saques que utilizem o saldo próprio somado ao limite do cheque especial (`saldo + limiteChequeEspecial >= valor`).
  - Caso o saldo próprio não seja suficiente, utiliza o cheque especial e registra o saldo em uso.
- **Sobrescrita de Métodos**:
  - `bool sacar(valor : double) override`
  - `void exibirDados() const override` — Chama `Conta::exibirDados()` e adiciona os dados específicos do cheque especial.

### 3. Classe Derivada: `ContaPoupanca`
- **Atributos privados (`private`)**:
  - `taxaJuros : double` (percentual de rendimento mensal)
- **Regra de Negócio de Saque**:
  - Permite saques limitados estritamente ao saldo disponível em conta (não possui cheque especial).
- **Método Específico**:
  - `void aplicarJuros() : void` — Calcula o rendimento (`saldo * taxaJuros / 100`), soma ao saldo e registra no histórico.
- **Sobrescrita de Métodos**:
  - `bool sacar(valor : double) override`
  - `void exibirDados() const override` — Chama `Conta::exibirDados()` e adiciona a taxa de juros da poupança.

---

## ⚙️ Conceitos de POO Aplicados

1. **Polimorfismo Dinâmico (Late Binding)**:
   - A coleção de contas armazena ponteiros da classe base `vector<Conta*> contas`. Chamadas como `conta->sacar(valor)` e `conta->exibirDados()` despacham em tempo de execução para a versão exata da classe derivada (`ContaCorrente` ou `ContaPoupanca`).
2. **Reaproveitamento de Código**:
   - As classes filhas aproveitam a implementação do método de exibição chamando diretamente `Conta::exibirDados()`, evitando duplicação de código.
3. **RTTI e `dynamic_cast`**:
   - Utilizado na operação de aplicação de rendimentos para garantir com segurança que apenas instâncias de `ContaPoupanca` recebam juros, barrando tentativas em contas correntes.
4. **Gerenciamento de Memória (`new` e `delete`)**:
   - Os objetos são criados com `new` e alocados dinamicamente; ao sair do programa, a memória de cada conta é devidamente liberada com `delete`.
5. **Histórico de Auditoria com Data e Hora**:
   - Cada operação (Abertura, Depósito, Saque, Rendimento de Juros) registra data/hora do sistema, valor movimentado e saldo resultante.

---

## 🚀 Como Compilar e Executar

### Pré-requisitos
- Compilador C++ com suporte a C++17 ou superior (`g++` ou `clang++`).
- Utilitário `make` (opcional, mas recomendado).

### Compilação com Make:
```bash
make
```

### Execução:
```bash
make run
# ou diretamente:
./caixa_eletronico
```

### Limpeza de Arquivos Compilados:
```bash
make clean
```

### Compilação Manual (sem Make):
```bash
g++ -std=c++17 -Wall -Wextra main.cpp Conta.cpp -o caixa_eletronico
./caixa_eletronico
```
