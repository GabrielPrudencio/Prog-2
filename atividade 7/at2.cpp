#include <iostream>
#include <string>
#include <iomanip> // Para formatação de decimais

class ContaBancaria {
private:
    std::string numeroConta;
    double saldo;

public:
    // Construtor
    ContaBancaria(std::string numeroConta) {
        this->numeroConta = numeroConta;
        this->saldo = 0.0; // Saldo iniciado em zero
    }

    // Getter para o saldo
    double getSaldo() const {
        return saldo;
    }

    // Getter para o número da conta
    std::string getNumeroConta() const {
        return numeroConta;
    }

    // Método para depositar
    void depositar(double valor) {
        if (valor <= 0) {
            std::cout << "Erro: Deposito de R$ " << valor << " invalido. O valor deve ser maior que zero.\n";
        } else {
            saldo += valor;
            std::cout << "Deposito de R$ " << valor << " realizado com sucesso.\n";
        }
    }

    // Método para sacar
    void sacar(double valor) {
        if (valor <= 0) {
            std::cout << "Erro: Saque de R$ " << valor << " invalido. O valor deve ser maior que zero.\n";
        } else if (valor > saldo) {
            std::cout << "Erro: Saque de R$ " << valor << " negado. Saldo insuficiente (Saldo atual: R$ " << saldo << ").\n";
        } else {
            saldo -= valor;
            std::cout << "Saque de R$ " << valor << " realizado com sucesso.\n";
        }
    }

    // Método auxiliar para exibir os dados
    void exibir() const {
        std::cout << "ContaBancaria [Conta: " << numeroConta << ", Saldo: R$ " << saldo << "]\n";
    }
};

// --- Programa Principal (Testes) ---
int main() {
    // Configura a formatação para exibir 2 casas decimais
    std::cout << std::fixed << std::setprecision(2);

    std::cout << "--- Criando Conta Bancaria ---\n";
    ContaBancaria minhaConta("98765-4");
    minhaConta.exibir();

    std::cout << "\n--- Testando Depositos ---\n";
    minhaConta.depositar(300.0);
    minhaConta.depositar(-50.0); // Deve rejeitar (não positivo)
    std::cout << "Saldo atual: R$ " << minhaConta.getSaldo() << "\n";

    std::cout << "\n--- Testando Saques ---\n";
    minhaConta.sacar(100.0);      // Saque válido
    minhaConta.sacar(500.0);      // Deve rejeitar (acima do saldo)
    minhaConta.sacar(0.0);        // Deve rejeitar (não positivo)

    std::cout << "\n--- Saldo Final ---\n";
    std::cout << "Saldo final da conta " << minhaConta.getNumeroConta() << ": R$ " << minhaConta.getSaldo() << "\n";

    return 0;
}