#include <iostream>

class Ponto {
private:
    double x;
    double y;

public:
    // 1. Construtor sem parâmetros (inicializa ambas com zero)
    Ponto() {
        this->x = 0.0;
        this->y = 0.0;
    }

    // 2. Construtor com parâmetros (recebe as duas coordenadas)
    Ponto(double x, double y) {
        this->x = x;
        this->y = y;
    }

    // Getters
    double getX() const {
        return x;
    }

    double getY() const {
        return y;
    }

    // Setters
    void setX(double x) {
        this->x = x;
    }

    void setY(double y) {
        this->y = y;
    }

    // Método auxiliar para exibir as coordenadas
    void exibir() const {
        std::cout << "Ponto [x = " << x << ", y = " << y << "]\n";
    }
};

// --- Programa Principal (Testes) ---
int main() {
    std::cout << "--- 1. Criando Ponto usando o construtor sem parametros ---\n";
    Ponto pontoOrigem; // Chama o construtor padrão (0, 0)
    pontoOrigem.exibir();

    std::cout << "\n--- 2. Criando Ponto usando o construtor com duas coordenadas ---\n";
    Ponto pontoPersonalizado(4.5, 9.1); // Chama o construtor parametrizado
    pontoPersonalizado.exibir();

    return 0;
}