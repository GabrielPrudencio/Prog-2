#ifndef EVENTO_H
#define EVENTO_H

#include <string>
#include <vector>
#include <memory>

using std::string;
using std::vector;
using std::unique_ptr;

class Fazenda;

// Classe base polimorfica para eventos aleatorios
class Evento {
protected:
    string titulo;

public:
    Evento(string titulo) : titulo(titulo) {}
    virtual ~Evento() {}

    // Aplica o efeito concreto do evento na fazenda
    virtual string aplicar(Fazenda& fazenda) = 0;
    string getTitulo() const { return titulo; }
};

class ChuvaAbencoada : public Evento {
public:
    ChuvaAbencoada() : Evento("Chuva Abencoada") {}
    string aplicar(Fazenda& fazenda) override;
};

class SecaForte : public Evento {
public:
    SecaForte() : Evento("Seca Forte") {}
    string aplicar(Fazenda& fazenda) override;
};

class PragaLavoura : public Evento {
public:
    PragaLavoura() : Evento("Praga na Lavoura") {}
    string aplicar(Fazenda& fazenda) override;
};

class AtaqueRaposa : public Evento {
public:
    AtaqueRaposa() : Evento("Ataque de Raposa") {}
    string aplicar(Fazenda& fazenda) override;
};

class FeiraLocal : public Evento {
public:
    FeiraLocal() : Evento("Feira na Cidade") {}
    string aplicar(Fazenda& fazenda) override;
};

class ColheitaFarta : public Evento {
public:
    ColheitaFarta() : Evento("Colheita Farta") {}
    string aplicar(Fazenda& fazenda) override;
};

// Gerencia o sorteio e execucao de eventos diarios
class GerenciadorEventos {
private:
    vector<unique_ptr<Evento>> eventos;

public:
    GerenciadorEventos();
    string sortearEAplicar(Fazenda& fazenda);
};

#endif