#ifndef ENTIDADE_FAZENDA_H
#define ENTIDADE_FAZENDA_H


#include <string>

using std::string;

// Recursos compartilhados durante atualizacoes e automacoes diarias
struct ContextoFazenda {
    int& agua;
    int& racao;
    int& estoqueColheita;
    int& protecaoGalinheiro;
    bool& temIrrigacaoAuto;
    bool& temColhedorAuto;
    bool& temAlimentadorAuto;
    string& logDia;
};

// Classe base abstrata de qualquer entidade da fazenda
class EntidadeFazenda {
protected:
    string nome;
    string categoria;
    int duracaoCiclo;   // Dias necessarios do ciclo completo
    int tempoRestante;  // Dias restantes para liberar colheita/coleta (0 = pronto)
    bool regadaHoje;
    bool alimentadoHoje;
    bool ativa;

public:
    EntidadeFazenda(string nome, string categoria, int duracaoCiclo);
    virtual ~EntidadeFazenda() {}

    // Atualiza o estado diario da entidade (polimorfismo)
    virtual void atualizar(ContextoFazenda& ctx) = 0;

    // Coleta producao pronta e reinicia tempoRestante para o proximo ciclo
    virtual int coletar();

    // Rega planta (marca regadaHoje) ou restaura durabilidade de estrutura
    virtual void cuidar(int& agua, int& dinheiro);

    // Alimenta manualmente um animal usando racao
    virtual bool alimentarManual(int& racao);

    string getNome() const;
    string getCategoria() const;
    int getTempoRestante() const;
    bool estaAtiva() const;
    bool estaRegadaHoje() const;
    bool estaAlimentadoHoje() const;
    virtual bool estaPronta() const;
    virtual string getResumo() const;
};

// --- PLANTAS ---
class Milho : public EntidadeFazenda {
public:
    Milho();
    void atualizar(ContextoFazenda& ctx) override;
};

class Morango : public EntidadeFazenda {
public:
    Morango();
    void atualizar(ContextoFazenda& ctx) override;
};

class Trigo : public EntidadeFazenda {
public:
    Trigo();
    void atualizar(ContextoFazenda& ctx) override;
};

class Tomate : public EntidadeFazenda {
public:
    Tomate();
    void atualizar(ContextoFazenda& ctx) override;
};

// --- ANIMAIS ---
class Galinha : public EntidadeFazenda {
public:
    Galinha();
    void atualizar(ContextoFazenda& ctx) override;
};

class Vaca : public EntidadeFazenda {
public:
    Vaca();
    void atualizar(ContextoFazenda& ctx) override;
};

class Ovelha : public EntidadeFazenda {
public:
    Ovelha();
    void atualizar(ContextoFazenda& ctx) override;
};

// --- ESTRUTURAS ---
class Irrigador : public EntidadeFazenda {
public:
    Irrigador();
    void atualizar(ContextoFazenda& ctx) override;
};

class Galinheiro : public EntidadeFazenda {
public:
    Galinheiro();
    void atualizar(ContextoFazenda& ctx) override;
};

class SistemaIrrigacao : public EntidadeFazenda {
public:
    SistemaIrrigacao();
    void atualizar(ContextoFazenda& ctx) override;
};

class ColhedorAutomatico : public EntidadeFazenda {
public:
    ColhedorAutomatico();
    void atualizar(ContextoFazenda& ctx) override;
};

class AlimentadorAutomatico : public EntidadeFazenda {
public:
    AlimentadorAutomatico();
    void atualizar(ContextoFazenda& ctx) override;
};

#endif