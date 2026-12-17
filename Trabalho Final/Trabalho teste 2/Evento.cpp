#include "Evento.h"
#include "Fazenda.h"
#include <cstdlib>

using namespace std;

// Adiciona +5 unidades de agua no reservatorio
string ChuvaAbencoada::aplicar(Fazenda& fazenda) {
    fazenda.alterarAgua(5);
    return "Chuva Abencoada: +5 de agua no reservatorio!";
}

// Reduz ate 4 unidades de agua
string SecaForte::aplicar(Fazenda& fazenda) {
    fazenda.alterarAgua(-4);
    return "Seca Forte: evaporou ate 4 unidades de agua.";
}

// Perde 1 unidade de produto no estoque
string PragaLavoura::aplicar(Fazenda& fazenda) {
    fazenda.alterarEstoque(-1);
    return "Praga na Lavoura: -1 produto perdido no estoque.";
}

// Perde R$ 25 se nao houver galinheiro ativo
string AtaqueRaposa::aplicar(Fazenda& fazenda) {
    if (fazenda.temProtecao()) {
        return "Ataque de Raposa: o Galinheiro protegeu os animais!";
    }
    fazenda.alterarDinheiro(-25);
    return "Ataque de Raposa: sem galinheiro, prejuizo de R$ 25!";
}

// Bonus financeiro de R$ 35 pela feira local
string FeiraLocal::aplicar(Fazenda& fazenda) {
    fazenda.alterarDinheiro(35);
    return "Feira na Cidade: bonus de vendas de +R$ 35!";
}

// Adiciona +2 produtos prontos no estoque
string ColheitaFarta::aplicar(Fazenda& fazenda) {
    fazenda.alterarEstoque(2);
    return "Colheita Farta: +2 produtos extras no estoque!";
}

// Registra todos os eventos disponiveis no vetor polimorfico
GerenciadorEventos::GerenciadorEventos() {
    eventos.push_back(make_unique<ChuvaAbencoada>());
    eventos.push_back(make_unique<SecaForte>());
    eventos.push_back(make_unique<PragaLavoura>());
    eventos.push_back(make_unique<AtaqueRaposa>());
    eventos.push_back(make_unique<FeiraLocal>());
    eventos.push_back(make_unique<ColheitaFarta>());
}

// Sorteia um evento aleatorio e aplica na fazenda
string GerenciadorEventos::sortearEAplicar(Fazenda& fazenda) {
    int indice = rand() % eventos.size();
    return eventos[indice]->aplicar(fazenda);
}