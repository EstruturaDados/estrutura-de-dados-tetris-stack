#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TAM_FILA 5
#define TAM_PILHA 3

// Estrutura para representar uma peça
typedef struct {
    char tipo;
    int id;
} Peca;

// Estrutura da Fila Circular
typedef struct {
    Peca pecas[TAM_FILA];
    int frente;
    int tras;
    int tamanho;
} FilaCircular;

// Estrutura da Pilha
typedef struct {
    Peca pecas[TAM_PILHA];
    int topo;
} PilhaLinear;

// Variáveis globais
int proxId = 1;

// Funções da Fila
void inicializarFila(FilaCircular *fila) {
    fila->frente = 0;
    fila->tras = -1;
    fila->tamanho = 0;
}

int filaVazia(FilaCircular *fila) {
    return fila->tamanho == 0;
}

int filaCheia(FilaCircular *fila) {
    return fila->tamanho == TAM_FILA;
}

// Gera uma peça aleatória
Peca gerarPeca() {
    Peca p;
    char tipos[] = {'I', 'O', 'T', 'L'};
    p.tipo = tipos[rand() % 4];
    p.id = proxId++;
    return p;
}

// Adiciona uma peça na fila
void enqueue(FilaCircular *fila, Peca p) {
    if (!filaCheia(fila)) {
        fila->tras = (fila->tras + 1) % TAM_FILA;
        fila->pecas[fila->tras] = p;
        fila->tamanho++;
    }
}

// Remove uma peça da fila
Peca dequeue(FilaCircular *fila) {
    Peca p = fila->pecas[fila->frente];
    if (!filaVazia(fila)) {
        fila->frente = (fila->frente + 1) % TAM_FILA;
        fila->tamanho--;
    }
    return p;
}

// Funções da Pilha
void inicializarPilha(PilhaLinear *pilha) {
    pilha->topo = -1;
}

int pilhaVazia(PilhaLinear *pilha) {
    return pilha->topo == -1;
}

int pilhaCheia(PilhaLinear *pilha) {
    return pilha->topo == TAM_PILHA - 1;
}

void push(PilhaLinear *pilha, Peca p) {
    if (!pilhaCheia(pilha)) {
        pilha->topo++;
        pilha->pecas[pilha->topo] = p;
    }
}

Peca pop(PilhaLinear *pilha) {
    Peca p = pilha->pecas[pilha->topo];
    if (!pilhaVazia(pilha)) {
        pilha->topo--;
    }
    return p;
}

// Funções de visualização
void mostrarFila(FilaCircular *fila) {
    printf("\nFila de Peças: ");
    if (filaVazia(fila)) {
        printf("Vazia");
        return;
    }
    
    int i = fila->frente;
    int count = 0;
    while (count < fila->tamanho) {
        printf("[%c-%d] ", fila->pecas[i].tipo, fila->pecas[i].id);
        i = (i + 1) % TAM_FILA;
        count++;
    }
    printf("\n");
}

void mostrarPilha(PilhaLinear *pilha) {
    printf("Pilha de Reserva: ");
    if (pilhaVazia(pilha)) {
        printf("Vazia");
    } else {
        for (int i = 0; i <= pilha->topo; i++) {
            printf("[%c-%d] ", pilha->pecas[i].tipo, pilha->pecas[i].id);
        }
    }
    printf("\n");
}

// Funções de troca (Nível Mestre)
void trocarPecaFrenteTopo(FilaCircular *fila, PilhaLinear *pilha) {
    if (filaVazia(fila) || pilhaVazia(pilha)) {
        printf("Erro: Fila vazia ou pilha vazia!\n");
        return;
    }

    Peca tempFila = fila->pecas[fila->frente];
    Peca tempPilha = pilha->pecas[pilha->topo];
    
    fila->pecas[fila->frente] = tempPilha;
    pilha->pecas[pilha->topo] = tempFila;
    
    printf("Peças trocadas com sucesso!\n");
}

void trocarTresPecas(FilaCircular *fila, PilhaLinear *pilha) {
    if (pilha->topo != TAM_PILHA - 1 || fila->tamanho < 3) {
        printf("Erro: A pilha deve estar cheia e a fila deve ter pelo menos 3 peças!\n");
        return;
    }

    Peca tempFila[3];
    Peca tempPilha[3];
    
    // Salva as peças da fila
    int idx = fila->frente;
    for (int i = 0; i < 3; i++) {
        tempFila[i] = fila->pecas[idx];
        idx = (idx + 1) % TAM_FILA;
    }
    
    // Salva as peças da pilha
    for (int i = 0; i < 3; i++) {
        tempPilha[i] = pilha->pecas[i];
    }
    
    // Troca as peças
    idx = fila->frente;
    for (int i = 0; i < 3; i++) {
        fila->pecas[idx] = tempPilha[i];
        pilha->pecas[i] = tempFila[i];
        idx = (idx + 1) % TAM_FILA;
    }
    
    printf("Três peças trocadas com sucesso!\n");
}

int main() {
    srand(time(NULL));
    
    FilaCircular fila;
    PilhaLinear pilha;
    int opcao;
    
    inicializarFila(&fila);
    inicializarPilha(&pilha);
    
    // Inicializa a fila com 5 peças
    for (int i = 0; i < TAM_FILA; i++) {
        enqueue(&fila, gerarPeca());
    }
    
    do {
        printf("\n=== TETRIS STACK ===\n");
        mostrarFila(&fila);
        mostrarPilha(&pilha);
        printf("\nEscolha uma opção:\n");
        printf("1 - Jogar peça\n");
        printf("2 - Enviar peça para reserva\n");
        printf("3 - Usar peça da reserva\n");
        printf("4 - Trocar peça da frente com topo da pilha\n");
        printf("5 - Trocar 3 primeiros da fila com os 3 da pilha\n");
        printf("0 - Sair\n");
        printf("Opção: ");
        scanf("%d", &opcao);
        
        switch(opcao) {
            case 1: // Jogar peça
                if (!filaVazia(&fila)) {
                    Peca p = dequeue(&fila);
                    printf("Jogou a peça [%c-%d]\n", p.tipo, p.id);
                    enqueue(&fila, gerarPeca());
                }
                break;
                
            case 2: // Enviar para reserva
                if (!filaVazia(&fila) && !pilhaCheia(&pilha)) {
                    Peca p = dequeue(&fila);
                    push(&pilha, p);
                    enqueue(&fila, gerarPeca());
                    printf("Peça [%c-%d] enviada para reserva\n", p.tipo, p.id);
                } else {
                    printf("Não é possível enviar para reserva!\n");
                }
                break;
                
            case 3: // Usar peça da reserva
                if (!pilhaVazia(&pilha)) {
                    Peca p = pop(&pilha);
                    printf("Usou a peça [%c-%d] da reserva\n", p.tipo, p.id);
                } else {
                    printf("Reserva vazia!\n");
                }
                break;
                
            case 4: // Trocar peça da frente com topo
                trocarPecaFrenteTopo(&fila, &pilha);
                break;
                
            case 5: // Trocar 3 peças
                trocarTresPecas(&fila, &pilha);
                break;
                
            case 0:
                printf("Obrigado por jogar!\n");
                break;
                
            default:
                printf("Opção inválida!\n");
        }
        
    } while (opcao != 0);
    
    return 0;
}

