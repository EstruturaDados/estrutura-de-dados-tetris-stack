#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TAMANHO_FILA 5   // número fixo de elementos na fila

// Estrutura
typedef struct {
    char nome;   // tipo da peça ('I', 'O', 'T', 'L')
    int id;      // identificador único
} Peca;

typedef struct {
    Peca itens[TAMANHO_FILA];  // array fixo de peças
    int inicio;                // posição do primeiro elemento
    int fim;                   // posição de inserção
    int qtd;                   // quantidade atual de elementos
} Fila;


// fila
void inicializarFila(Fila *f) {
    f->inicio = 0;
    f->fim = 0;
    f->qtd = 0;
}

int filaCheia(Fila *f) {
    return f->qtd == TAMANHO_FILA;
}

int filaVazia(Fila *f) {
    return f->qtd == 0;
}

void enfileirar(Fila *f, Peca p) {
    if (filaCheia(f)) {
        printf("⚠️ Fila cheia! Não é possível inserir nova peça.\n");
        return;
    }
    f->itens[f->fim] = p;
    f->fim = (f->fim + 1) % TAMANHO_FILA; // avanço circular
    f->qtd++;
}

Peca desenfileirar(Fila *f) {
    Peca removida = {'-', -1};
    if (filaVazia(f)) {
        printf("⚠️ Fila vazia! Não há peças para jogar.\n");
        return removida;
    }
    removida = f->itens[f->inicio];
    f->inicio = (f->inicio + 1) % TAMANHO_FILA; // avanço circular
    f->qtd--;
    return removida;
}

void mostrarFila(Fila *f) {
    if (filaVazia(f)) {
        printf("Fila vazia.\n");
        return;
    }
    printf("\nFila de peças:\n");
    int i, pos = f->inicio;
    for (i = 0; i < f->qtd; i++) {
        printf("[%c %d] ", f->itens[pos].nome, f->itens[pos].id);
        pos = (pos + 1) % TAMANHO_FILA;
    }
    printf("\n");
}


// função para gerar peça automaticamente
Peca gerarPeca(int id) {
    char tipos[] = {'I', 'O', 'T', 'L'};
    Peca nova;
    nova.nome = tipos[rand() % 4]; // escolhe tipo aleatório
    nova.id = id;
    return nova;
}

int main() {
    Fila fila;
    inicializarFila(&fila);
    srand(time(NULL));

    int opcao, contadorId = 0;

    // Inicializa fila com peças
    for (int i = 0; i < TAMANHO_FILA; i++) {
        enfileirar(&fila, gerarPeca(contadorId++));
    }

    do {
        mostrarFila(&fila);

        printf("\nOpções:\n");
        printf("1 - Jogar peça (dequeue)\n");
        printf("2 - Inserir nova peça (enqueue)\n");
        printf("0 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1: {
                Peca jogada = desenfileirar(&fila);
                if (jogada.id != -1) {
                    printf("👉 Peça jogada: [%c %d]\n", jogada.nome, jogada.id);
                }
                break;
            }
            case 2: {
                enfileirar(&fila, gerarPeca(contadorId++));
                break;
            }
            case 0:
                printf("Saindo do jogo...\n");
                break;
            default:
                printf("⚠️ Opção inválida!\n");
        }

    } while (opcao != 0);

    return 0;
}
