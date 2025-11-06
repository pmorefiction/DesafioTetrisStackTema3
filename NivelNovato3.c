#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TAM_FILA 5  // Tamanho fixo da fila

// ----------------------
// Estrutura de uma peça
// ----------------------
typedef struct {
    char nome;  // Tipo da peça: 'I', 'O', 'T', 'L'
    int id;     // Identificador único
} Peca;

// ----------------------
// Estrutura da fila
// ----------------------
typedef struct {
    Peca elementos[TAM_FILA];
    int inicio;  // Índice do primeiro elemento
    int fim;     // Índice da última posição livre
    int total;   // Total de elementos atualmente na fila
} Fila;

// ----------------------
// Protótipos de funções
// ----------------------
void inicializarFila(Fila *f);
int filaVazia(Fila *f);
int filaCheia(Fila *f);
void enfileirar(Fila *f, Peca nova);
Peca desenfileirar(Fila *f);
void exibirFila(Fila *f);
Peca gerarPeca();

// ----------------------
// Função principal
// ----------------------
int main() {
    Fila fila;
    int opcao;
    int contadorID = 0; // Controla o ID único de cada peça

    srand(time(NULL));  // Inicializa o gerador de números aleatórios
    inicializarFila(&fila);

    // Preenche a fila inicial com 5 peças
    for (int i = 0; i < TAM_FILA; i++) {
        Peca nova = gerarPeca();
        nova.id = contadorID++;
        enfileirar(&fila, nova);
    }

    // Loop principal do menu
    do {
        printf("\n------------------------------\n");
        printf("      Fila de Pecas Futuras\n");
        printf("------------------------------\n");
        exibirFila(&fila);

        printf("\nOpções:\n");
        printf("1 - Jogar peca (dequeue)\n");
        printf("2 - Inserir nova peca (enqueue)\n");
        printf("0 - Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                if (!filaVazia(&fila)) {
                    Peca jogada = desenfileirar(&fila);
                    printf("\nPeca jogada: [%c %d]\n", jogada.nome, jogada.id);
                } else {
                    printf("\nA fila esta vazia! Nenhuma peca para jogar.\n");
                }
                break;

            case 2:
                if (!filaCheia(&fila)) {
                    Peca nova = gerarPeca();
                    nova.id = contadorID++;
                    enfileirar(&fila, nova);
                    printf("\nNova peca gerada e adicionada: [%c %d]\n", nova.nome, nova.id);
                } else {
                    printf("\nA fila está cheia! Espere jogar uma peca.\n");
                }
                break;

            case 0:
                printf("\nEncerrando o simulador de fila do Tetris Stack...\n");
                break;

            default:
                printf("\nOpção invalida. Tente novamente.\n");
        }

    } while (opcao != 0);

    return 0;
}

// ----------------------
// Implementações das funções
// ----------------------

void inicializarFila(Fila *f) {
    f->inicio = 0;
    f->fim = 0;
    f->total = 0;
}

int filaVazia(Fila *f) {
    return (f->total == 0);
}

int filaCheia(Fila *f) {
    return (f->total == TAM_FILA);
}

void enfileirar(Fila *f, Peca nova) {
    if (filaCheia(f)) return;

    f->elementos[f->fim] = nova;
    f->fim = (f->fim + 1) % TAM_FILA;
    f->total++;
}

Peca desenfileirar(Fila *f) {
    Peca removida = {'-', -1};

    if (filaVazia(f)) return removida;

    removida = f->elementos[f->inicio];
    f->inicio = (f->inicio + 1) % TAM_FILA;
    f->total--;

    return removida;
}

void exibirFila(Fila *f) {
    printf("\nFila de peças:\n");

    if (filaVazia(f)) {
        printf("[vazia]\n");
        return;
    }

    int i = f->inicio;
    for (int count = 0; count < f->total; count++) {
        printf("[%c %d] ", f->elementos[i].nome, f->elementos[i].id);
        i = (i + 1) % TAM_FILA;
    }
    printf("\n");
}

Peca gerarPeca() {
    Peca p;
    char tipos[] = {'I', 'O', 'T', 'L'};
    p.nome = tipos[rand() % 4];
    p.id = -1;
    return p;
}
