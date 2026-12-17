#include <iostream>
#include <string>

class Gato {
private:
    std::string nome;
    int idade;
    double peso;

public:
    // Construtor
    Gato(std::string nome, int idade, double peso) {
        this->nome = nome;
        this->idade = idade;
        this->peso = 0.0;
        setPeso(peso); // Utiliza o setter para garantir a validação inicial
    }

    // Getters
    std::string getNome() const {
        return nome;
    }

    int getIdade() const {
        return idade;
    }

    double getPeso() const {
        return peso;
    }

    // Setter de peso com validação (rejeita valores <= 0)
    void setPeso(double peso) {
        if (peso <= 0) {
            std::cout << "Erro: Peso inválido (" << peso << " kg). O peso deve ser maior que zero.\n";
        } else {
            this->peso = peso;
        }
    }

    // Método auxiliar para exibir os dados
    void exibir() const {
        std::cout << "Gato [Nome: " << nome << ", Idade: " << idade << " anos, Peso: " << peso << " kg]\n";
    }
};

// --- Programa Principal (Testes) ---
int main() {
    std::cout << "--- Testando a criacao de um Gato valido ---\n";
    Gato meuGato("Mingau", 3, 4.5);
    meuGato.exibir();

    std::cout << "\n--- Testando alteracao de peso valida ---\n";
    meuGato.setPeso(5.0);
    std::cout << "Novo peso de " << meuGato.getNome() << ": " << meuGato.getPeso() << " kg\n";

    std::cout << "\n--- Testando alteracao de peso invalida (<= 0) ---\n";
    meuGato.setPeso(-1.5); // Deve rejeitar
    meuGato.setPeso(0.0);  // Deve rejeitar
    std::cout << "Peso apos tentativas invalidas: " << meuGato.getPeso() << " kg\n";

    return 0;
}