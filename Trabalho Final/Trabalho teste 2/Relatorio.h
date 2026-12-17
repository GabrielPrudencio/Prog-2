#ifndef RELATORIO_H
#define RELATORIO_H

#include <string>
#include <vector>

using std::string;
using std::vector;

// Estrutura que guarda o resumo de um dia especifico
struct RegistroDia {
    int dia;
    string evento;
    string resumoEntidades;
    int ganhosDia;
    int gastosDia;
    int saldoFinal;
    int estoqueFinal;
};

// Classe responsavel por guardar o historico e exportar relatorio estilizado
class Relatorio {
private:
    vector<RegistroDia> historico;

public:
    void registrarDia(const RegistroDia& reg);
    void exibirUltimoDia() const;
    void exportarArquivoEstilizado(const string& caminho, const string& motivoFim) const;
};

#endif