#include <iostream>
#include <iomanip> // Para formatação de casas decimais

class Termometro {
private:
    double temperaturaCelsius;

public:
    // Construtor com valor padrão de 25.0 °C
    Termometro(double temperaturaCelsius = 25.0) {
        this->temperaturaCelsius = 25.0; // Valor padrão seguro antes da validação
        setTemperaturaCelsius(temperaturaCelsius); // Valida o valor passado na criação
    }

    // Getter para Celsius
    double getTemperaturaCelsius() const {
        return temperaturaCelsius;
    }

    // Setter para Celsius com validação do zero absoluto (-273.15 °C)
    void setTemperaturaCelsius(double temperatura) {
        if (temperatura < -273.15) {
            std::cout << "Erro: " << temperatura << " °C e invalida. A temperatura nao pode ficar abaixo do zero absoluto (-273.15 °C).\n";
        } else {
            this->temperaturaCelsius = temperatura;
        }
    }

    // Getter para Fahrenheit (calculado dinamicamente, sem atributo adicional)
    double getTemperaturaFahrenheit() const {
        return temperaturaCelsius * 9.0 / 5.0 + 32.0;
    }

    // Método auxiliar para exibir os dados
    void exibir() const {
        std::cout << "Termometro [Celsius: " << temperaturaCelsius << " °C, Fahrenheit: " << getTemperaturaFahrenheit() << " °F]\n";
    }
};

// --- Programa Principal (Testes) ---
int main() {
    // Configura a formatação para exibir 2 casas decimais
    std::cout << std::fixed << std::setprecision(2);

    std::cout << "--- Criando Termometro (padrao 25.0 °C) ---\n";
    Termometro termometro;
    termometro.exibir();

    std::cout << "\n--- Testando alteracao para temperatura valida ---\n";
    termometro.setTemperaturaCelsius(37.5);
    std::cout << "Celsius: " << termometro.getTemperaturaCelsius() << " °C\n";
    std::cout << "Fahrenheit: " << termometro.getTemperaturaFahrenheit() << " °F\n";

    std::cout << "\n--- Testando temperatura abaixo do zero absoluto ---\n";
    termometro.setTemperaturaCelsius(-300.0); // Deve rejeitar
    std::cout << "Temperatura apos tentativa invalida: " << termometro.getTemperaturaCelsius() << " °C\n";

    return 0;
}