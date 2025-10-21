#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define TAM_FILA 5
#define TAM_PILHA 3

const char* tipos[] = {"I", "O", "T", "L"};
#define NUM_TIPOS 4

typedef struct {
    int id;
    char nome[3];
} Peca;

typedef enum {JOGAR, RESERVAR, USAR_RESERVA, TROCAR, DESFAZER, INVERTER, NENHUMA} UltimaAcao;

typedef struct {
    UltimaAcao acao;
    Peca pecaFila;
    Peca pecaPilha;
} Historico;

Peca gerarPeca(int id) {
    Peca p;
    p.id = id;
    strcpy(p.nome, tipos[rand() % NUM_TIPOS]);
    return p;
}

void exibirFila(Peca fila[], int ini, int fim, int qtd) {
    printf("\nFila de Peças (frente -> fim):\n");
    if (qtd == 0) {
        printf("(Fila vazia)\n");
        return;
    }
    int idx = ini;
    for (int i = 0; i < qtd; i++) {
        printf("[%d] %s  ", fila[idx].id, fila[idx].nome);
        idx = (idx + 1) % TAM_FILA;
    }
    printf("\n");
}

void exibirPilha(Peca pilha[], int topo) {
    printf("Pilha de Reserva (topo -> base):\n");
    if (topo == 0) {
        printf("(Pilha vazia)\n");
        return;
    }
    for (int i = topo-1; i >= 0; i--) {
        printf("[%d] %s  ", pilha[i].id, pilha[i].nome);
    }
    printf("\n");
}

// Troca topo da pilha com frente da fila
void trocarTopoFila(Peca fila[], int ini, Peca pilha[], int topo) {
    if (topo == 0) {
        printf("Pilha vazia!\n");
        return;
    }
    Peca temp = pilha[topo-1];
    pilha[topo-1] = fila[ini];
    fila[ini] = temp;
    printf("Troca realizada!\n");
}

// Inverte fila com pilha
void inverterFilaPilha(Peca fila[], int ini, int fim, int qtd, Peca pilha[], int topo) {
    if (qtd == 0 && topo == 0) {
        printf("Nada para inverter!\n");
        return;
    }
    // Copia fila para temp
    Peca tempFila[TAM_FILA];
    int idx = ini;
    for (int i = 0; i < qtd; i++) {
        tempFila[i] = fila[idx];
        idx = (idx + 1) % TAM_FILA;
    }
    // Copia pilha para temp
    Peca tempPilha[TAM_PILHA];
    for (int i = 0; i < topo; i++) tempPilha[i] = pilha[i];
    // Inverte
    // Fila recebe pilha (do topo para base)
    int j = 0;
    for (int i = topo-1; i >= 0 && j < TAM_FILA; i--, j++) fila[(ini+j)%TAM_FILA] = tempPilha[i];
    // Pilha recebe fila (da frente para fim)
    for (int i = 0; i < qtd && i < TAM_PILHA; i++) pilha[i] = tempFila[i];
    printf("Fila e pilha invertidas!\n");
}

int main() {
    srand((unsigned int)time(NULL));
    Peca fila[TAM_FILA];
    int ini = 0, fim = 0, qtd = 0, proxId = 1;
    for (int i = 0; i < TAM_FILA; i++) {
        fila[i] = gerarPeca(proxId++);
        fim = (fim + 1) % TAM_FILA;
        qtd++;
    }
    Peca pilha[TAM_PILHA];
    int topo = 0;
    Historico hist = {NENHUMA, {0, ""}, {0, ""}};
    int opcao;
    do {
        exibirFila(fila, ini, fim, qtd);
        exibirPilha(pilha, topo);
        printf("\nMenu:\n1 - Jogar peça\n2 - Reservar peça\n3 - Usar peça reservada\n4 - Trocar topo da pilha com frente da fila\n5 - Desfazer última jogada\n6 - Inverter fila com pilha\n0 - Sair\nEscolha: ");
        scanf("%d", &opcao);
        getchar();
        switch(opcao) {
            case 1: // Jogar peça
                if (qtd == 0) {
                    printf("Fila vazia!\n");
                } else {
                    printf("Peça jogada: [%d] %s\n", fila[ini].id, fila[ini].nome);
                    hist.acao = JOGAR;
                    hist.pecaFila = fila[ini];
                    ini = (ini + 1) % TAM_FILA;
                    qtd--;
                    fila[fim] = gerarPeca(proxId++);
                    fim = (fim + 1) % TAM_FILA;
                    qtd++;
                }
                break;
            case 2: // Reservar peça
                if (qtd == 0) {
                    printf("Fila vazia!\n");
                } else if (topo == TAM_PILHA) {
                    printf("Pilha cheia!\n");
                } else {
                    pilha[topo++] = fila[ini];
                    printf("Peça reservada: [%d] %s\n", fila[ini].id, fila[ini].nome);
                    hist.acao = RESERVAR;
                    hist.pecaFila = fila[ini];
                    ini = (ini + 1) % TAM_FILA;
                    qtd--;
                    fila[fim] = gerarPeca(proxId++);
                    fim = (fim + 1) % TAM_FILA;
                    qtd++;
                }
                break;
            case 3: // Usar peça reservada
                if (topo == 0) {
                    printf("Pilha vazia!\n");
                } else {
                    printf("Peça usada da reserva: [%d] %s\n", pilha[topo-1].id, pilha[topo-1].nome);
                    hist.acao = USAR_RESERVA;
                    hist.pecaPilha = pilha[topo-1];
                    topo--;
                }
                break;
            case 4: // Trocar topo da pilha com frente da fila
                trocarTopoFila(fila, ini, pilha, topo);
                hist.acao = TROCAR;
                break;
            case 5: // Desfazer última jogada
                switch(hist.acao) {
                    case JOGAR:
                        ini = (ini - 1 + TAM_FILA) % TAM_FILA;
                        fila[ini] = hist.pecaFila;
                        qtd++;
                        fim = (fim - 1 + TAM_FILA) % TAM_FILA;
                        qtd--;
                        printf("Desfeito: peça jogada retornou à fila.\n");
                        break;
                    case RESERVAR:
                        ini = (ini - 1 + TAM_FILA) % TAM_FILA;
                        fila[ini] = hist.pecaFila;
                        qtd++;
                        fim = (fim - 1 + TAM_FILA) % TAM_FILA;
                        qtd--;
                        topo--;
                        printf("Desfeito: peça reservada retornou à fila.\n");
                        break;
                    case USAR_RESERVA:
                        pilha[topo++] = hist.pecaPilha;
                        printf("Desfeito: peça usada retornou à pilha.\n");
                        break;
                    case TROCAR:
                        trocarTopoFila(fila, ini, pilha, topo);
                        printf("Desfeito: troca revertida.\n");
                        break;
                    default:
                        printf("Nada para desfazer!\n");
                }
                hist.acao = NENHUMA;
                break;
            case 6: // Inverter fila com pilha
                inverterFilaPilha(fila, ini, fim, qtd, pilha, topo);
                hist.acao = INVERTER;
                break;
            case 0:
                printf("Saindo...\n");
                break;
            default:
                printf("Opção inválida!\n");
        }
    } while (opcao != 0);
    return 0;
}
