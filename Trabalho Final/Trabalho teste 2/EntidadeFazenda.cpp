#include "EntidadeFazenda.h"

using namespace std;

// Inicializa atributos e define tempoRestante igual a duracaoCiclo
EntidadeFazenda::EntidadeFazenda(string nome, string categoria, int duracaoCiclo)
    : nome(nome), categoria(categoria), duracaoCiclo(duracaoCiclo),
      tempoRestante(duracaoCiclo), regadaHoje(false),
      alimentadoHoje(false), ativa(true) {}

// Coleta producao quando pronta e reinicia a contagem de dias
int EntidadeFazenda::coletar() {
    if (!estaPronta()) return 0;
    tempoRestante = duracaoCiclo;
    return 1;
}

// Rega planta gastando 1 agua (apenas se ainda nao estiver pronta e nao regada hoje)
void EntidadeFazenda::cuidar(int& agua, int& dinheiro) {
    if (categoria == "Planta" && !estaPronta() && !regadaHoje && agua > 0) {
        agua--;
        regadaHoje = true;
    } else if (categoria == "Estrutura" && dinheiro >= 10) {
        dinheiro -= 10;
        tempoRestante = duracaoCiclo;
    }
}

// Alimenta animal manualmente gastando 1 racao (apenas se ainda nao pronto e nao alimentado hoje)
bool EntidadeFazenda::alimentarManual(int& racao) {
    if (categoria != "Animal") return false;
    if (estaPronta() || alimentadoHoje) return false;
    if (racao <= 0) return false;

    racao--;
    alimentadoHoje = true;
    return true;
}

string EntidadeFazenda::getNome() const { return nome; }
string EntidadeFazenda::getCategoria() const { return categoria; }
int EntidadeFazenda::getTempoRestante() const { return tempoRestante; }
bool EntidadeFazenda::estaAtiva() const { return ativa; }
bool EntidadeFazenda::estaRegadaHoje() const { return regadaHoje; }
bool EntidadeFazenda::estaAlimentadoHoje() const { return alimentadoHoje; }
bool EntidadeFazenda::estaPronta() const { return tempoRestante <= 0; }

// Monta texto resumido mostrando dias restantes para colheita/coleta
string EntidadeFazenda::getResumo() const {

    
    string texto = "[" + categoria + "] " + nome;

    if (categoria == "Planta") {
        if (estaPronta()) {
            texto += " [PRONTO PARA COLHER]";
        } else {
            texto += " | Faltam " + to_string(tempoRestante) + " dia(s)";
            texto += regadaHoje ? " [Regada]" : " [Nao regada]";
        }
    } else if (categoria == "Animal") {
        if (estaPronta()) {
            texto += " [RECURSO PRONTO]";
        } else {
            texto += " | Faltam " + to_string(tempoRestante) + " dia(s)";
            texto += alimentadoHoje ? " [Alimentado]" : " [Com fome]";
        }
    } else {
        texto += " (Durabilidade: " + to_string(tempoRestante) + "/" + to_string(duracaoCiclo) + ")";
    }

    return texto;
}

// --- PLANTAS ---
Milho::Milho() : EntidadeFazenda("Milho", "Planta", 3) {}

// Reduz 1 dia para colheita apenas se foi regada hoje; reseta regadaHoje
void Milho::atualizar(ContextoFazenda& ctx) {
    if (!estaPronta()) {
        if (regadaHoje) {
            tempoRestante--;
            if (tempoRestante < 0) tempoRestante = 0;
            ctx.logDia += "Milho regado avancou (-1 dia). ";
        } else {
            ctx.logDia += "Milho nao foi regado hoje. ";
        }
    } else {
        ctx.logDia += "Milho pronto para colher. ";
    }
    regadaHoje = false;
}

Morango::Morango() : EntidadeFazenda("Morango", "Planta", 4) {}

// Reduz 1 dia para colheita apenas se foi regado hoje
void Morango::atualizar(ContextoFazenda& ctx) {
    if (!estaPronta()) {
        if (regadaHoje) {
            tempoRestante--;
            if (tempoRestante < 0) tempoRestante = 0;
            ctx.logDia += "Morango regado avancou (-1 dia). ";
        } else {
            ctx.logDia += "Morango nao foi regado hoje. ";
        }
    } else {
        ctx.logDia += "Morango pronto para colher. ";
    }
    regadaHoje = false;
}

Trigo::Trigo() : EntidadeFazenda("Trigo", "Planta", 2) {}

// Reduz 1 dia para colheita apenas se foi regado hoje
void Trigo::atualizar(ContextoFazenda& ctx) {
    if (!estaPronta()) {
        if (regadaHoje) {
            tempoRestante--;
            if (tempoRestante < 0) tempoRestante = 0;
            ctx.logDia += "Trigo regado avancou (-1 dia). ";
        } else {
            ctx.logDia += "Trigo nao foi regado hoje. ";
        }
    } else {
        ctx.logDia += "Trigo pronto para colher. ";
    }
    regadaHoje = false;
}

Tomate::Tomate() : EntidadeFazenda("Tomate", "Planta", 3) {}

// Reduz 1 dia para colheita apenas se foi regado hoje
void Tomate::atualizar(ContextoFazenda& ctx) {
    if (!estaPronta()) {
        if (regadaHoje) {
            tempoRestante--;
            if (tempoRestante < 0) tempoRestante = 0;
            ctx.logDia += "Tomate regado avancou (-1 dia). ";
        } else {
            ctx.logDia += "Tomate nao foi regado hoje. ";
        }
    } else {
        ctx.logDia += "Tomate pronto para colher. ";
    }
    regadaHoje = false;
}

// --- ANIMAIS ---
Galinha::Galinha() : EntidadeFazenda("Galinha", "Animal", 2) {}

// Reduz 1 dia do ciclo se alimentada hoje; reseta alimentadoHoje
void Galinha::atualizar(ContextoFazenda& ctx) {
    if (!estaPronta()) {
        if (alimentadoHoje) {
            tempoRestante--;
            if (tempoRestante < 0) tempoRestante = 0;
            ctx.logDia += "Galinha alimentada avancou (-1 dia). ";
        } else {
            ctx.logDia += "Galinha sem alimento hoje. ";
        }
    } else {
        ctx.logDia += "Galinha com ovo pronto. ";
    }
    alimentadoHoje = false;
}

Vaca::Vaca() : EntidadeFazenda("Vaca", "Animal", 3) {}

// Reduz 1 dia do ciclo se alimentada hoje; reseta alimentadoHoje
void Vaca::atualizar(ContextoFazenda& ctx) {
    if (!estaPronta()) {
        if (alimentadoHoje) {
            tempoRestante--;
            if (tempoRestante < 0) tempoRestante = 0;
            ctx.logDia += "Vaca alimentada avancou (-1 dia). ";
        } else {
            ctx.logDia += "Vaca sem alimento hoje. ";
        }
    } else {
        ctx.logDia += "Vaca com leite pronto. ";
    }
    alimentadoHoje = false;
}

Ovelha::Ovelha() : EntidadeFazenda("Ovelha", "Animal", 3) {}

// Reduz 1 dia do ciclo se alimentada hoje; reseta alimentadoHoje
void Ovelha::atualizar(ContextoFazenda& ctx) {
    if (!estaPronta()) {
        if (alimentadoHoje) {
            tempoRestante--;
            if (tempoRestante < 0) tempoRestante = 0;
            ctx.logDia += "Ovelha alimentada avancou (-1 dia). ";
        } else {
            ctx.logDia += "Ovelha sem alimento hoje. ";
        }
    } else {
        ctx.logDia += "Ovelha com la pronta. ";
    }
    alimentadoHoje = false;
}

// --- ESTRUTURAS ---
Irrigador::Irrigador() : EntidadeFazenda("Irrigador", "Estrutura", 4) {}

// Gera +2 unidades de agua por dia
void Irrigador::atualizar(ContextoFazenda& ctx) {
    if (tempoRestante > 0) {
        ctx.agua += 2;
        tempoRestante--;
        ctx.logDia += "Irrigador +2 agua. ";
    }
}

Galinheiro::Galinheiro() : EntidadeFazenda("Galinheiro", "Estrutura", 5) {}

// Garante protecao contra raposa enquanto inteiro
void Galinheiro::atualizar(ContextoFazenda& ctx) {
    if (tempoRestante > 0) {
        ctx.protecaoGalinheiro = 1;
        tempoRestante--;
        ctx.logDia += "Galinheiro protegeu. ";
    }
}

SistemaIrrigacao::SistemaIrrigacao() : EntidadeFazenda("Sistema de Irrigacao", "Estrutura", 1) {}

// Ativa irrigacao automatica no dia
void SistemaIrrigacao::atualizar(ContextoFazenda& ctx) {
    ctx.temIrrigacaoAuto = true;
    ctx.logDia += "Sistema de Irrigacao ativo. ";
}

ColhedorAutomatico::ColhedorAutomatico() : EntidadeFazenda("Colhedor Automatico", "Estrutura", 1) {}

// Ativa colhedor automatico de animais no dia
void ColhedorAutomatico::atualizar(ContextoFazenda& ctx) {
    ctx.temColhedorAuto = true;
    ctx.logDia += "Colhedor Automatico ativo. ";
}

AlimentadorAutomatico::AlimentadorAutomatico() : EntidadeFazenda("Alimentador Automatico", "Estrutura", 1) {}

// Ativa alimentador automatico de animais no dia
void AlimentadorAutomatico::atualizar(ContextoFazenda& ctx) {
    ctx.temAlimentadorAuto = true;
    ctx.logDia += "Alimentador Automatico ativo. ";
}