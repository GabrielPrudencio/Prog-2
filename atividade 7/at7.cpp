#include <iostream>
#include <iomanip> // Para formatação de casas decimais

class Retangulo {
private:
    double largura;
    double altura;

public:
    // Construtor
    Retangulo(double largura, double altura) {
        this->largura = 0.0;
        this->altura = 0.0;
        // Utiliza os setters para garantir a validação já na criação
        setLargura(largura);
        setAltura(altura);
    }

    // Getters
    double getLargura() const {
        return largura;
    }

    double getAltura() const {
        return altura;
    }

    // Setters com validação (apenas valores positivos > 0)
    void setLargura(double largura) {
        if (largura > 0) {
            this->largura = largura;
        } else {
            std::cout << "Erro: Largura invalida (" << largura << "). O valor deve ser maior que zero.\n";
        }
    }

    void setAltura(double altura) {
        if (altura > 0) {
            this->altura = altura;
        } else {
            std::cout << "Erro: Altura invalida (" << altura << "). O valor deve ser maior que zero.\n";
        }
    }

    // Métodos para cálculo de área e perímetro
    double calcularArea() const {
        return largura * altura;
    }

    double calcularPerimetro() const {
        return 2 * (largura + altura);
    }

    // Método auxiliar para exibir os dados
    void exibir() const {
        std::cout << "Retangulo [Largura: " << largura << ", Altura: " << altura 
                  << " | Area: " << calcularArea() 
                  << ", Perimetro: " << calcularPerimetro() << "]\n";
    }
};

// --- Programa Principal (Testes e Comparações) ---
int main() {
    // Configura a formatação para exibir 2 casas decimais
    std::cout << std::fixed << std::setprecision(2);

    std::cout << "--- 1. Criando Retangulos com dimensoes diferentes ---\n";
    Retangulo ret1(5.0, 3.0);
    Retangulo ret2(10.0, 2.0);
    Retangulo ret3(4.0, 4.0);

    ret1.exibir();
    ret2.exibir();
    ret3.exibir();

    std::cout << "\n--- 2. Comparando Resultados de Area ---\n";
    double area1 = ret1.calcularArea();
    double area2 = ret2.calcularArea();
    
    std::cout << "Area do Retangulo 1: " << area1 << "\n";
    std::cout << "Area do Retangulo 2: " << area2 << "\n";
    
    if (area1 > area2) {
        std::cout << "O Retangulo 1 possui uma area maior que o Retangulo 2.\n";
    } else if (area2 > area1) {
        std::cout << "O Retangulo 2 possui uma area maior que o Retangulo 1.\n";
    } else {
        std::cout << "Ambos os retangulos possuem a mesma area.\n";
    }

    std::cout << "\n--- 3. Testando validacao com valores invalidos (<= 0) ---\n";
    ret1.setLargura(-2.0); // Deve rejeitar
    ret1.setAltura(0.0);   // Deve rejeitar
    std::cout << "Dimensoes finais do Retangulo 1 apos tentativas invalidas: Largura = " 
              << ret1.getLargura() << ", Altura = " << ret1.getAltura() << "\n";

    return 0;
}