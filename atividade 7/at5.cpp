#include <iostream>
#include <string>
#include <iomanip> // Para formatação de casas decimais

class Produto {
private:
    std::string codigo;
    std::string descricao;
    double preco;

public:
    // Construtor
    Produto(std::string codigo, std::string descricao, double preco) {
        this->codigo = codigo;
        this->descricao = descricao;
        this->preco = 0.0;
        setPreco(preco); // Validação inicial do preço
    }

    // Métodos públicos para consultar os dados (Getters)
    std::string getCodigo() const {
        return codigo;
    }

    std::string getDescricao() const {
        return descricao;
    }

    double getPreco() const {
        return preco;
    }

    // Método público para alterar o preço com validação (apenas valores > 0)
    void setPreco(double preco) {
        if (preco > 0) {
            this->preco = preco;
            std::cout << "Preco atualizado para R$ " << preco << " com sucesso.\n";
        } else {
            std::cout << "Erro: O preco R$ " << preco << " e invalido. Deve ser maior que zero.\n";
        }
    }

    // Método auxiliar para exibir os dados
    void exibir() const {
        std::cout << "Produto [Codigo: " << codigo << ", Descricao: '" << descricao << "', Preco: R$ " << preco << "]\n";
    }
};

// --- Programa Principal (Testes e Demonstração) ---
int main() {
    // Configura a formatação para exibir 2 casas decimais
    std::cout << std::fixed << std::setprecision(2);

    std::cout << "--- 1. Criando um Produto Valido ---\n";
    Produto produto1("PROD01", "Mouse Sem Fio", 120.00);
    produto1.exibir();

    std::cout << "\n--- 2. Testando alteracao de preco (Validacao) ---\n";
    produto1.setPreco(99.90);  // Válido
    produto1.setPreco(0.00);   // Inválido (deve rejeitar)
    produto1.setPreco(-15.50); // Inválido (deve rejeitar)
    std::cout << "Preco final atual: R$ " << produto1.getPreco() << "\n";

    std::cout << "\n--- 3. Demonstrando Protecao de Atributos Privados ---\n";
    std::cout << "Em C++, o encapsulamento protege os atributos em tempo de compilacao.\n";
    std::cout << "Se tentassemos escrever 'std::cout << produto1.preco;' no codigo fonte,\n";
    std::cout << "o compilador emitiria um erro informando que o membro e privado.\n";
    
    // A linha abaixo geraria um erro de compilação (mantida comentada para o programa executar):
    // std::cout << produto1.preco; 

    return 0;
}