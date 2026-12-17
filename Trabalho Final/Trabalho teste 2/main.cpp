#include <iostream>
#include <cstdlib>
#include <ctime>
#include "Fazenda.h"

using namespace std;

// Exibe menu principal da sede com espacamento claro
void mostrarMenuSede() {
    cout << "  === MENU DA SEDE ===\n\n";
    cout << "    1. Ir para as plantacoes\n";
    cout << "    2. Verificar animais\n";
    cout << "    3. Ir para as lojas\n";
    cout << "    4. Comprar Agua ou Racao (R$ 15)\n";
    cout << "    5. Passar o dia\n\n";
    cout << "    0. Encerrar e gerar relatorio\n";
    cout << "\n  Escolha uma opcao: ";
}

// Exibe opcoes de sementes em lista vertical para facilitar leitura
void mostrarOpcoesPlantas() {
    cout << "\n  Escolha a semente:\n";
    cout << "    1. Milho   (R$ 20)\n";
    cout << "    2. Morango (R$ 30)\n";
    cout << "    3. Trigo   (R$ 18)\n";
    cout << "    4. Tomate  (R$ 28)\n";
    cout << "  Opcao: ";
}

// Submenu 1: Plantacoes
void menuPlantacoes(Fazenda& fazenda) {
    int op = -1;
    while (op != 0) {
        fazenda.mostrarPlantacoes();
        bool podeColher = fazenda.temPlantaPronta();

        cout << "  === ACOES: PLANTACOES ===\n\n";
        cout << "    1. Plantar\n";
        cout << "    2. Regar\n";
        if (podeColher) {
            cout << "    3. Colher  [DISPONIVEL]\n\n";
        } else {
            cout << "    3. Colher  [Nenhuma planta pronta]\n\n";
        }
        cout << "    0. Voltar para a sede\n";
        cout << "\n  Escolha uma opcao: ";
        cin >> op;

        if (op == 1) {
            mostrarOpcoesPlantas();
            int tipo;
            cin >> tipo;
            fazenda.plantarCultivo(tipo);
        } else if (op == 2) {
            fazenda.regarPlantacoes();
        } else if (op == 3) {
            if (podeColher) fazenda.colherPlantacoes();
            else cout << "\n  [Aviso] Ainda nao ha plantas prontas para colher.\n";
        }
    }
    cout << "\n  Voltando para a sede...\n";
}

// Submenu 2: Verificar animais
void menuAnimais(Fazenda& fazenda) {
    int op = -1;
    while (op != 0) {
        fazenda.mostrarAnimais();
        bool podeColetar = fazenda.temRecursoAnimalPronto();

        cout << "  === ACOES: ANIMAIS ===\n\n";
        cout << "    1. Alimentar animais\n";
        if (podeColetar) {
            cout << "    2. Colher recursos dos animais  [DISPONIVEL]\n\n";
        } else {
            cout << "    2. Colher recursos dos animais  [Nenhum recurso pronto]\n\n";
        }
        cout << "    0. Voltar para a sede\n";
        cout << "\n  Escolha uma opcao: ";
        cin >> op;

        if (op == 1) {
            fazenda.alimentarAnimais();
        } else if (op == 2) {
            if (podeColetar) fazenda.coletarAnimais();
            else cout << "\n  [Aviso] Nenhum recurso animal pronto no momento.\n";
        }
    }
    cout << "\n  Voltando para a sede...\n";
}

// Submenu de compras dentro das lojas
void menuComprar(Fazenda& fazenda) {
    int op = -1;
    while (op != 0) {
        cout << "\n  === LOJA: COMPRAR ===\n\n";
        cout << "    1. Plantas (sementes)\n";
        cout << "    2. Animais (desbloquear na fazenda)\n";
        cout << "    3. Estruturas\n\n";
        cout << "    0. Voltar\n";
        cout << "\n  Escolha uma opcao: ";
        cin >> op;

        if (op == 1) {
            mostrarOpcoesPlantas();
            int tipo;
            cin >> tipo;
            fazenda.comprarPlanta(tipo);
        } else if (op == 2) {
            cout << "\n  Escolha o animal:\n";
            cout << "    1. Galinha (R$ 40)\n";
            cout << "    2. Vaca    (R$ 60)\n";
            cout << "    3. Ovelha  (R$ 50)\n";
            cout << "  Opcao: ";
            int tipo;
            cin >> tipo;
            fazenda.comprarAnimal(tipo);
        } else if (op == 3) {
            int limiteAtual = fazenda.getLimitePlantacoes();
            cout << "\n  Escolha a estrutura:\n";
            cout << "    1. Sistema de Irrigacao    (R$ 80)\n";
            cout << "    2. Colhedor Automatico     (R$ 90)\n";
            cout << "    3. Alimentador Automatico  (R$ 85)\n";
            cout << "    4. Galinheiro              (R$ 45)\n";
            if (limiteAtual == 6) {
                cout << "    5. Ampliar area de plantio (6 -> 12 areas - R$ 90)\n";
            } else if (limiteAtual == 12) {
                cout << "    5. Ampliar area de plantio (12 -> 18 areas - R$ 140)\n";
            } else {
                cout << "    5. Ampliar area de plantio [MAXIMO 18 ATINGIDO]\n";
            }
            cout << "  Opcao: ";
            int tipo;
            cin >> tipo;
            fazenda.comprarEstrutura(tipo);
        }
    }
}

// Submenu 3: Ir para as lojas
void menuLojas(Fazenda& fazenda) {
    int op = -1;
    while (op != 0) {
        cout << "\n  === LOJAS ===\n\n";
        cout << "    1. Vender colheitas\n";
        cout << "    2. Comprar\n\n";
        cout << "    0. Voltar para a sede\n";
        cout << "\n  Escolha uma opcao: ";
        cin >> op;

        if (op == 1) {
            fazenda.venderEstoque();
        } else if (op == 2) {
            menuComprar(fazenda);
        }
    }
    cout << "\n  Voltando para a sede...\n";
}

int main() {
    srand(static_cast<unsigned int>(time(0)));
    Fazenda fazenda;
    int opcao = -1;

    while (!fazenda.jogoTerminou() && opcao != 0) {
        fazenda.mostrarStatus();
        mostrarMenuSede();
        cin >> opcao;

        if (opcao == 1) menuPlantacoes(fazenda);
        else if (opcao == 2) menuAnimais(fazenda);
        else if (opcao == 3) menuLojas(fazenda);
        else if (opcao == 4) {
            cout << "\n  Escolha o suprimento:\n";
            cout << "    1. Agua  (+8 un. - R$ 15)\n";
            cout << "    2. Racao (+8 un. - R$ 15)\n";
            cout << "  Opcao: ";
            int sup;
            cin >> sup;
            fazenda.comprarSuprimento(sup);
        } else if (opcao == 5) {
            fazenda.passarDia();
        }
    }

    cout << "\n\n+----------------------------------------------------------+\n";
    cout << "|  FIM DE JOGO                                             |\n";
    cout << "+----------------------------------------------------------+\n";
    cout << "  " << fazenda.getMotivoTermino() << "\n";
    fazenda.finalizarRelatorio();

    return 0;
}