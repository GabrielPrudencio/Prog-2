#include "Fazenda.h"
#include <iostream>
#include <iomanip>
#include <algorithm>

using namespace std;

// Inicia a fazenda com limite inicial de 6 areas de plantio (maximo 18)
Fazenda::Fazenda()
    : dia(1), maxDias(100), dinheiro(180), metaDinheiro(2500),
      agua(12), racao(12), estoqueColheita(0), protecaoGalinheiro(0),
      limitePlantacoes(6), maxLimitePlantacoes(18),
      ganhosDia(0), gastosDia(0) {
    entidades.push_back(make_unique<Milho>());
    entidades.push_back(make_unique<Galinha>());
}

// Conta quantas plantas estao ocupando area de plantio agora
int Fazenda::contarPlantacoesAtivas() const {
    int total = 0;
    for (size_t i = 0; i < entidades.size(); i++) {
        if (entidades[i]->getCategoria() == "Planta") {
            total++;
        }
    }
    return total;
}

int Fazenda::getLimitePlantacoes() const {
    return limitePlantacoes;
}

// Exibe o painel principal da sede de forma limpa e espacada
void Fazenda::mostrarStatus() const {
    cout << "\n\n+----------------------------------------------------------+\n";
    cout << "|  SEDE DA FAZENDA                       DIA " << setw(3) << dia << "/" << maxDias << "  |\n";
    cout << "+----------------------------------------------------------+\n";
    cout << "  Dinheiro : R$ " << dinheiro << "   (Meta: R$ " << metaDinheiro << ")\n";
    cout << "  Agua     : " << agua << " un.     |   Racao   : " << racao << " un.\n";
    cout << "  Estoque  : " << estoqueColheita << " item(ns) prontos para venda\n";
    cout << "  Plantio  : " << contarPlantacoesAtivas() << "/" << limitePlantacoes
         << " areas ocupadas (Max: " << maxLimitePlantacoes << ")\n";
    cout << "+----------------------------------------------------------+\n";

    cout << "\n  Itens ativos na fazenda:\n";
    if (entidades.empty()) {
        cout << "    (nenhum item cadastrado)\n";
    } else {
        for (size_t i = 0; i < entidades.size(); i++) {
            cout << "    " << setw(2) << (i + 1) << ". " << entidades[i]->getResumo() << "\n";
        }
    }
    cout << "\n";
}

// Exibe plantas, ocupacao da area e agua disponivel
void Fazenda::mostrarPlantacoes() const {
    int ocupadas = contarPlantacoesAtivas();
    cout << "\n\n+----------------------------------------------------------+\n";
    cout << "|  AREA DE PLANTACOES (" << ocupadas << "/" << limitePlantacoes << ")          Agua: " << setw(4) << agua << " un.  |\n";
    cout << "+----------------------------------------------------------+\n";

    int cont = 0;
    for (size_t i = 0; i < entidades.size(); i++) {
        if (entidades[i]->getCategoria() == "Planta") {
            cont++;
            cout << "    " << setw(2) << cont << ". " << entidades[i]->getResumo() << "\n";
        }
    }
    if (cont == 0) {
        cout << "    Nenhuma planta cultivada no momento.\n";
    }
    cout << "+----------------------------------------------------------+\n\n";
}

// Verifica se ha pelo menos uma planta pronta para colher
bool Fazenda::temPlantaPronta() const {
    for (size_t i = 0; i < entidades.size(); i++) {
        if (entidades[i]->getCategoria() == "Planta" && entidades[i]->estaPronta()) {
            return true;
        }
    }
    return false;
}

// Planta semente escolhida respeitando o limite atual de areas de plantio
void Fazenda::plantarCultivo(int tipo) {
    comprarPlanta(tipo);
}

// Rega plantas manualmente gastando agua
void Fazenda::regarPlantacoes() {
    if (agua <= 0) {
        cout << "\n  [Aviso] Sem agua para regar!\n";
        return;
    }
    int regadas = 0;
    for (size_t i = 0; i < entidades.size(); i++) {
        if (entidades[i]->getCategoria() == "Planta" && !entidades[i]->estaPronta() && !entidades[i]->estaRegadaHoje() && agua > 0) {
            entidades[i]->cuidar(agua, dinheiro);
            regadas++;
        }
    }
    if (regadas > 0) {
        cout << "\n  [OK] Plantas regadas hoje: " << regadas << "\n";
    } else {
        cout << "\n  [Aviso] Nenhuma planta precisou ser regada agora.\n";
    }
}

// Colhe plantas prontas, envia ao estoque e remove o campo da plantacao
void Fazenda::colherPlantacoes() {
    int colhidas = 0;

    for (size_t i = 0; i < entidades.size(); i++) {
        if (entidades[i]->getCategoria() == "Planta" && entidades[i]->estaPronta()) {
            colhidas += entidades[i]->coletar();
        }
    }

    // Remove as plantas ja colhidas para liberar a area para novo plantio
    entidades.erase(
        remove_if(entidades.begin(), entidades.end(),
            [](const unique_ptr<EntidadeFazenda>& item) {
                return item->getCategoria() == "Planta" && item->estaPronta();
            }),
        entidades.end()
    );

    estoqueColheita += colhidas;
    cout << "\n  [OK] Colheita enviada ao estoque: " << colhidas
         << " item(ns). Campos colhidos liberados para novo plantio!\n";
}

// Exibe condicoes atuais dos animais de forma clara
void Fazenda::mostrarAnimais() const {
    cout << "\n\n+----------------------------------------------------------+\n";
    cout << "|  AREA DOS ANIMAIS                      Racao: " << setw(4) << racao << " un.  |\n";
    cout << "+----------------------------------------------------------+\n";

    int cont = 0;
    for (size_t i = 0; i < entidades.size(); i++) {
        if (entidades[i]->getCategoria() == "Animal") {
            cont++;
            cout << "    " << setw(2) << cont << ". " << entidades[i]->getResumo() << "\n";
        }
    }
    if (cont == 0) {
        cout << "    Nenhum animal desbloqueado na fazenda.\n";
    }
    cout << "+----------------------------------------------------------+\n\n";
}

// Verifica se algum animal tem recurso pronto para coleta
bool Fazenda::temRecursoAnimalPronto() const {
    for (size_t i = 0; i < entidades.size(); i++) {
        if (entidades[i]->getCategoria() == "Animal" && entidades[i]->estaPronta()) {
            return true;
        }
    }
    return false;
}

// Alimenta manualmente os animais disponiveis usando racao
void Fazenda::alimentarAnimais() {
    int alimentados = 0;
    for (size_t i = 0; i < entidades.size(); i++) {
        if (entidades[i]->alimentarManual(racao)) {
            alimentados++;
        }
    }
    if (alimentados > 0) {
        cout << "\n  [OK] Animais alimentados hoje: " << alimentados << "\n";
    } else {
        cout << "\n  [Aviso] Nenhum animal alimentado (verifique racao ou se ja foram alimentados).\n";
    }
}

// Coleta produtos prontos dos animais e envia ao estoque
void Fazenda::coletarAnimais() {
    int coletados = 0;
    for (size_t i = 0; i < entidades.size(); i++) {
        if (entidades[i]->getCategoria() == "Animal" && entidades[i]->estaPronta()) {
            coletados += entidades[i]->coletar();
        }
    }
    estoqueColheita += coletados;
    cout << "\n  [OK] Recursos animais enviados ao estoque: " << coletados << "\n";
}

// Vende todas as colheitas/produtos acumulados no estoque
void Fazenda::venderEstoque() {
    if (estoqueColheita <= 0) {
        cout << "\n  [Aviso] Estoque vazio para venda.\n";
        return;
    }
    int ganho = estoqueColheita * 25;
    dinheiro += ganho;
    ganhosDia += ganho;
    cout << "\n  [OK] Vendeu " << estoqueColheita << " itens por R$ " << ganho << "!\n";
    estoqueColheita = 0;
}

// Compra sementes de plantas se houver dinheiro e area disponivel
void Fazenda::comprarPlanta(int tipo) {
    if (contarPlantacoesAtivas() >= limitePlantacoes) {
        cout << "\n  [Aviso] Limite de areas de plantio atingido (" << limitePlantacoes
             << "). Amplie a area na loja!\n";
        return;
    }

    int custo = 0;
    if (tipo == 1) custo = 20;      // Milho
    else if (tipo == 2) custo = 30; // Morango
    else if (tipo == 3) custo = 18; // Trigo
    else if (tipo == 4) custo = 28; // Tomate
    else {
        cout << "\n  [Erro] Opcao invalida.\n";
        return;
    }

    if (dinheiro < custo) {
        cout << "\n  [Aviso] Dinheiro insuficiente!\n";
        return;
    }

    dinheiro -= custo;
    gastosDia += custo;

    if (tipo == 1) entidades.push_back(make_unique<Milho>());
    else if (tipo == 2) entidades.push_back(make_unique<Morango>());
    else if (tipo == 3) entidades.push_back(make_unique<Trigo>());
    else if (tipo == 4) entidades.push_back(make_unique<Tomate>());

    cout << "\n  [OK] Semente comprada e plantada! (" << contarPlantacoesAtivas()
         << "/" << limitePlantacoes << ")\n";
}

// Desbloqueia/compra animais na fazenda
void Fazenda::comprarAnimal(int tipo) {
    int custo = 0;
    if (tipo == 1) custo = 40;      // Galinha
    else if (tipo == 2) custo = 60; // Vaca
    else if (tipo == 3) custo = 50; // Ovelha
    else {
        cout << "\n  [Erro] Opcao invalida.\n";
        return;
    }

    if (dinheiro < custo) {
        cout << "\n  [Aviso] Dinheiro insuficiente!\n";
        return;
    }

    dinheiro -= custo;
    gastosDia += custo;

    if (tipo == 1) entidades.push_back(make_unique<Galinha>());
    else if (tipo == 2) entidades.push_back(make_unique<Vaca>());
    else if (tipo == 3) entidades.push_back(make_unique<Ovelha>());

    cout << "\n  [OK] Animal adicionado a fazenda!\n";
}

// Amplia o limite de areas de plantio em +6 (6 -> 12 -> 18)
void Fazenda::ampliarAreaPlantio() {
    if (limitePlantacoes >= maxLimitePlantacoes) {
        cout << "\n  [Aviso] Area de plantio ja esta no maximo de "
             << maxLimitePlantacoes << " areas!\n";
        return;
    }

    int custo = (limitePlantacoes == 6) ? 90 : 140;
    if (dinheiro < custo) {
        cout << "\n  [Aviso] Dinheiro insuficiente para ampliar (custa R$ " << custo << ")!\n";
        return;
    }

    dinheiro -= custo;
    gastosDia += custo;
    limitePlantacoes += 6;

    cout << "\n  [OK] Area de plantio ampliada para " << limitePlantacoes << " areas simultaneas!\n";
}

// Compra estruturas de automacao, protecao ou amplia area de plantio
void Fazenda::comprarEstrutura(int tipo) {
    if (tipo == 5) {
        ampliarAreaPlantio();
        return;
    }

    int custo = 0;
    if (tipo == 1) custo = 80;      // Sistema de Irrigacao
    else if (tipo == 2) custo = 90; // Colhedor Automatico
    else if (tipo == 3) custo = 85; // Alimentador Automatico
    else if (tipo == 4) custo = 45; // Galinheiro
    else {
        cout << "\n  [Erro] Opcao invalida.\n";
        return;
    }

    if (dinheiro < custo) {
        cout << "\n  [Aviso] Dinheiro insuficiente!\n";
        return;
    }

    dinheiro -= custo;
    gastosDia += custo;

    if (tipo == 1) entidades.push_back(make_unique<SistemaIrrigacao>());
    else if (tipo == 2) entidades.push_back(make_unique<ColhedorAutomatico>());
    else if (tipo == 3) entidades.push_back(make_unique<AlimentadorAutomatico>());
    else if (tipo == 4) entidades.push_back(make_unique<Galinheiro>());

    cout << "\n  [OK] Estrutura instalada na fazenda!\n";
}

// Compra pacotes de agua ou racao
void Fazenda::comprarSuprimento(int tipo) {
    if (dinheiro < 15) {
        cout << "\n  [Aviso] Dinheiro insuficiente (custa R$ 15).\n";
        return;
    }
    if (tipo == 1) {
        dinheiro -= 15;
        gastosDia += 15;
        agua += 8;
        cout << "\n  [OK] +8 unidades de agua adicionadas!\n";
    } else if (tipo == 2) {
        dinheiro -= 15;
        gastosDia += 15;
        racao += 8;
        cout << "\n  [OK] +8 unidades de racao adicionadas!\n";
    } else {
        cout << "\n  [Erro] Opcao invalida.\n";
    }
}

// Avanca 1 dia, aplica automacoes, reduz dias restantes de itens cuidados e sorteia evento
void Fazenda::passarDia() {
    string logDia = "";
    protecaoGalinheiro = 0;

    bool temIrrigacaoAuto = false;
    bool temColhedorAuto = false;
    bool temAlimentadorAuto = false;

    ContextoFazenda ctx{
        agua, racao, estoqueColheita, protecaoGalinheiro,
        temIrrigacaoAuto, temColhedorAuto, temAlimentadorAuto, logDia
    };

    for (size_t i = 0; i < entidades.size(); i++) {
        if (entidades[i]->getCategoria() == "Estrutura") {
            entidades[i]->atualizar(ctx);
        }
    }

    if (temIrrigacaoAuto && agua > 0) {
        for (size_t i = 0; i < entidades.size(); i++) {
            if (entidades[i]->getCategoria() == "Planta" && !entidades[i]->estaPronta() && !entidades[i]->estaRegadaHoje() && agua > 0) {
                entidades[i]->cuidar(agua, dinheiro);
            }
        }
        logDia += "Irrigacao automatica regou plantas. ";
    }

    if (temAlimentadorAuto) {
        int animaisSemComida = 0;
        for (size_t i = 0; i < entidades.size(); i++) {
            if (entidades[i]->getCategoria() == "Animal" && !entidades[i]->estaPronta() && !entidades[i]->estaAlimentadoHoje()) {
                animaisSemComida++;
            }
        }
        if (racao >= animaisSemComida && animaisSemComida > 0) {
            for (size_t i = 0; i < entidades.size(); i++) {
                entidades[i]->alimentarManual(racao);
            }
            logDia += "Alimentador automatico alimentou animais. ";
        }
    }

    for (size_t i = 0; i < entidades.size(); i++) {
        if (entidades[i]->getCategoria() != "Estrutura") {
            entidades[i]->atualizar(ctx);
        }
    }

    if (temColhedorAuto) {
        int autoColetado = 0;
        for (size_t i = 0; i < entidades.size(); i++) {
            if (entidades[i]->getCategoria() == "Animal" && entidades[i]->estaPronta()) {
                autoColetado += entidades[i]->coletar();
            }
        }
        estoqueColheita += autoColetado;
        if (autoColetado > 0) {
            logDia += "Colhedor automatico coletou " + to_string(autoColetado) + " item(ns). ";
        }
    }

    string eventoMsg = gerenciadorEventos.sortearEAplicar(*this);

    RegistroDia reg{dia, eventoMsg, logDia, ganhosDia, gastosDia, dinheiro, estoqueColheita};
    relatorio.registrarDia(reg);
    relatorio.exibirUltimoDia();

    ganhosDia = 0;
    gastosDia = 0;
    dia++;
}

// Termina apenas ao bater a meta financeira, falencia total ou 100 dias
bool Fazenda::jogoTerminou() const {
    return (dia > maxDias) || (dinheiro >= metaDinheiro) || (dinheiro <= 0 && estoqueColheita == 0);
}

string Fazenda::getMotivoTermino() const {
    if (dinheiro >= metaDinheiro) return "Vitoria! Voce atingiu a meta financeira de R$ 2500!";
    if (dinheiro <= 0 && estoqueColheita == 0) return "Falencia! Voce ficou sem dinheiro e sem estoque.";
    return "Fim dos 100 dias de simulacao!";
}

void Fazenda::finalizarRelatorio() const {
    relatorio.exportarArquivoEstilizado("relatorio_fazenda.html", getMotivoTermino());
    cout << "\n  [OK] Relatorio com resumo e graficos salvo em 'relatorio_fazenda.html'.\n\n";
}

void Fazenda::alterarDinheiro(int valor) {
    dinheiro += valor;
    if (valor > 0) ganhosDia += valor;
    else gastosDia += (-valor);
    if (dinheiro < 0) dinheiro = 0;
}

void Fazenda::alterarAgua(int valor) {
    agua += valor;
    if (agua < 0) agua = 0;
}

void Fazenda::alterarEstoque(int valor) {
    estoqueColheita += valor;
    if (estoqueColheita < 0) estoqueColheita = 0;
}

bool Fazenda::temProtecao() const {
    return protecaoGalinheiro > 0;
}