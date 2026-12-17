#include "Relatorio.h"
#include <iostream>
#include <fstream>

using namespace std;

// Adiciona o resumo de um dia no historico
void Relatorio::registrarDia(const RegistroDia& reg) {
    historico.push_back(reg);
}

// Mostra o resumo do ultimo dia no terminal
void Relatorio::exibirUltimoDia() const {
    if (historico.empty()) return;
    const RegistroDia& r = historico.back();

    cout << "\n\n+----------------------------------------------------------+\n";
    cout << "|  RELATORIO DO DIA " << r.dia << "\n";
    cout << "+----------------------------------------------------------+\n";
    cout << "  Evento   : " << r.evento << "\n";
    cout << "  Situacao : " << r.resumoEntidades << "\n";
    cout << "  Ganhos   : R$ " << r.ganhosDia << "   |   Gastos : R$ " << r.gastosDia << "\n";
    cout << "  Saldo    : R$ " << r.saldoFinal << "   |   Estoque: " << r.estoqueFinal << "\n";
    cout << "+----------------------------------------------------------+\n\n";
}

// Calcula totais e escreve o bloco de resumo com graficos em barras no HTML
static void escreverResumoComGraficos(ofstream& arq, const vector<RegistroDia>& historico) {
    int totalGanhos = 0;
    int totalGastos = 0;
    int maiorSaldo = 1;
    int maiorEstoque = 1;

    for (size_t i = 0; i < historico.size(); i++) {
        totalGanhos += historico[i].ganhosDia;
        totalGastos += historico[i].gastosDia;
        if (historico[i].saldoFinal > maiorSaldo) maiorSaldo = historico[i].saldoFinal;
        if (historico[i].estoqueFinal > maiorEstoque) maiorEstoque = historico[i].estoqueFinal;
    }

    int saldoAtual = historico.empty() ? 0 : historico.back().saldoFinal;
    int lucroLiquido = totalGanhos - totalGastos;

    arq << "<div class='resumo-box'>";
    arq << "<h2>Resumo Geral da Simulacao</h2>";
    arq << "<p><strong>Dias jogados:</strong> " << historico.size()
        << " | <strong>Saldo final:</strong> R$ " << saldoAtual
        << " | <strong>Total ganho:</strong> R$ " << totalGanhos
        << " | <strong>Total gasto:</strong> R$ " << totalGastos
        << " | <strong>Balanco:</strong> R$ " << lucroLiquido << "</p>";

    arq << "<h3>Grafico 1: Evolucao do Saldo por Dia (R$)</h3>";
    for (size_t i = 0; i < historico.size(); i++) {
        int largura = (historico[i].saldoFinal * 100) / maiorSaldo;
        if (largura < 2) largura = 2;
        arq << "<div class='linha-grafico'>"
            << "<span class='rotulo'>Dia " << historico[i].dia << "</span>"
            << "<div class='barra saldo' style='width:" << largura << "%'></div>"
            << "<span class='valor'>R$ " << historico[i].saldoFinal << "</span>"
            << "</div>";
    }

    arq << "<h3>Grafico 2: Estoque de Produtos por Dia</h3>";
    for (size_t i = 0; i < historico.size(); i++) {
        int largura = (historico[i].estoqueFinal * 100) / maiorEstoque;
        if (historico[i].estoqueFinal > 0 && largura < 4) largura = 4;
        arq << "<div class='linha-grafico'>"
            << "<span class='rotulo'>Dia " << historico[i].dia << "</span>"
            << "<div class='barra estoque' style='width:" << largura << "%'></div>"
            << "<span class='valor'>" << historico[i].estoqueFinal << "</span>"
            << "</div>";
    }

    arq << "</div>";
}

// Gera o relatorio HTML estilizado pronto para imprimir/salvar em PDF
void Relatorio::exportarArquivoEstilizado(const string& caminho, const string& motivoFim) const {
    ofstream arq(caminho);
    if (!arq.is_open()) {
        cout << "\n  [Erro] Nao foi possivel criar o arquivo de relatorio.\n";
        return;
    }

    arq << "<!DOCTYPE html><html lang='pt-BR'><head><meta charset='UTF-8'>";
    arq << "<title>Relatorio da Fazenda</title>";
    arq << "<style>";
    arq << "body { font-family: Georgia, serif; background: #f4f1ea; color: #2f3e2e; padding: 30px; }";
    arq << "h1 { color: #3b5e2b; border-bottom: 3px solid #6b8e23; padding-bottom: 8px; }";
    arq << ".banner { background: #dce8d2; padding: 12px; border-left: 5px solid #4a7023; margin-bottom: 20px; }";
    arq << ".resumo-box { background: #ffffff; border: 1px solid #c5d1b8; padding: 16px; margin-bottom: 24px; }";
    arq << ".linha-grafico { display: flex; align-items: center; margin: 6px 0; font-size: 13px; }";
    arq << ".rotulo { width: 65px; font-weight: bold; }";
    arq << ".barra { height: 16px; border-radius: 3px; margin-right: 8px; }";
    arq << ".barra.saldo { background: #4a7023; }";
    arq << ".barra.estoque { background: #c98a2e; }";
    arq << ".valor { font-size: 13px; }";
    arq << "table { width: 100%; border-collapse: collapse; background: #ffffff; }";
    arq << "th { background: #4a7023; color: white; padding: 10px; text-align: left; }";
    arq << "td { border: 1px solid #c5d1b8; padding: 8px; font-size: 14px; }";
    arq << "tr:nth-child(even) { background: #f7faf3; }";
    arq << "</style></head><body>";

    arq << "<h1>Relatorio Final - Simulador de Fazenda</h1>";
    arq << "<div class='banner'><strong>Resultado da Simulacao:</strong> " << motivoFim << "</div>";

    escreverResumoComGraficos(arq, historico);

    arq << "<h2>Historico Diario</h2>";
    arq << "<table><tr><th>Dia</th><th>Evento</th><th>Entidades</th><th>Ganhos</th><th>Gastos</th><th>Saldo</th><th>Estoque</th></tr>";

    for (size_t i = 0; i < historico.size(); i++) {
        const RegistroDia& r = historico[i];
        arq << "<tr>"
            << "<td>" << r.dia << "</td>"
            << "<td>" << r.evento << "</td>"
            << "<td>" << r.resumoEntidades << "</td>"
            << "<td>R$ " << r.ganhosDia << "</td>"
            << "<td>R$ " << r.gastosDia << "</td>"
            << "<td><strong>R$ " << r.saldoFinal << "</strong></td>"
            << "<td>" << r.estoqueFinal << "</td>"
            << "</tr>";
    }

    arq << "</table></body></html>";
    arq.close();
}