#include <iostream>
#include <string>

class Livro {
private:
    std::string titulo;
    std::string autor;
    int numeroPaginas;

public:
    // Construtor
    Livro(std::string titulo, std::string autor, int numeroPaginas) {
        this->titulo = titulo;
        this->autor = autor;
        this->numeroPaginas = 0;
        setNumeroPaginas(numeroPaginas); // Validação inicial de páginas
    }

    // Getters
    std::string getTitulo() const {
        return titulo;
    }

    std::string getAutor() const {
        return autor;
    }

    int getNumeroPaginas() const {
        return numeroPaginas;
    }

    // Setters
    void setTitulo(std::string titulo) {
        if (!titulo.empty()) {
            this->titulo = titulo;
        } else {
            std::cout << "Erro: O titulo nao pode ser vazio.\n";
        }
    }

    void setAutor(std::string autor) {
        if (!autor.empty()) {
            this->autor = autor;
        } else {
            std::cout << "Erro: O autor nao pode ser vazio.\n";
        }
    }

    void setNumeroPaginas(int numeroPaginas) {
        if (numeroPaginas > 0) {
            this->numeroPaginas = numeroPaginas;
        } else {
            std::cout << "Erro: Numero de paginas invalido (" << numeroPaginas << "). Deve ser maior que zero.\n";
        }
    }

    // Método auxiliar para exibir os dados
    void exibir() const {
        std::cout << "Livro [Titulo: '" << titulo << "', Autor: '" << autor << "', Paginas: " << numeroPaginas << "]\n";
    }
};

// --- Programa Principal (Testes) ---
int main() {
    std::cout << "--- Instanciando Tres Livros ---\n";
    Livro livro1("Dom Casmurro", "Machado de Assis", 256);
    Livro livro2("O Pequeno Principe", "Antoine de Saint-Exupery", 96);
    Livro livro3("1984", "George Orwell", 328);

    livro1.exibir();
    livro2.exibir();
    livro3.exibir();

    std::cout << "\n--- Testando alteracao com setter ---\n";
    livro1.setNumeroPaginas(300);
    std::cout << "Novo numero de paginas de '" << livro1.getTitulo() << "': " << livro1.getNumeroPaginas() << "\n";

    return 0;
}