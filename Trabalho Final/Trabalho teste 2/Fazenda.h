#ifndef FAZENDA_H
#define FAZENDA_H

#include <vector>
#include <memory>
#include <string>
#include "EntidadeFazenda.h"
#include "Evento.h"
#include "Relatorio.h"

using std::vector;
using std::unique_ptr;
using std::string;

// Gerencia os recursos, entidades, eventos e historico da fazenda
class Fazenda {
private:
    int dia;
    int maxDias;
    int dinheiro;
    int metaDinheiro;
    int agua;
    int racao;
    int estoqueColheita;
    int protecaoGalinheiro;
    int limitePlantacoes;     // Inicia em 6 e pode ir ate 18 (+6 por ampliacao)
    int maxLimitePlantacoes;  // Teto maximo de 18 areas simultaneas

    int ganhosDia;
    int gastosDia;

    vector<unique_ptr<EntidadeFazenda>> entidades;
    GerenciadorEventos gerenciadorEventos;
    Relatorio relatorio;

public:
    Fazenda();

    void mostrarStatus() const;

    // Area das plantacoes
    void mostrarPlantacoes() const;
    int contarPlantacoesAtivas() const;
    int getLimitePlantacoes() const;
    bool temPlantaPronta() const;
    void plantarCultivo(int tipo);
    void regarPlantacoes();
    void colherPlantacoes();

    // Area dos animais
    void mostrarAnimais() const;
    bool temRecursoAnimalPronto() const;
    void alimentarAnimais();
    void coletarAnimais();

    // Area das lojas
    void venderEstoque();
    void comprarPlanta(int tipo);
    void comprarAnimal(int tipo);
    void comprarEstrutura(int tipo);
    void ampliarAreaPlantio();

    // Suprimentos e passagem de tempo
    void comprarSuprimento(int tipo);
    void passarDia();

    bool jogoTerminou() const;
    string getMotivoTermino() const;
    void finalizarRelatorio() const;

    // Ajustes usados pelos eventos aleatorios
    void alterarDinheiro(int valor);
    void alterarAgua(int valor);
    void alterarEstoque(int valor);
    bool temProtecao() const;
};

#endif