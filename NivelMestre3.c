#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TAM_FILA 5
#define TAM_PILHA 3

// ----------------------
// Estrutura de uma peca
// ----------------------
typedef struct {
    char nome;  // Tipo da peca: 'I', 'O', 'T', 'L'
    int id;     // Identificador unico
} Peca;

// ----------------------
// Estrutura da fila circular
// ----------------------
typedef struct {
    Peca elementos[TAM_FILA];
    int inicio;
    int fim;
    int total;
} Fila;

// ----------------------
// Estrutura da pilha
// ----------------------
typedef struct {
    Peca elementos[TAM_PILHA];
    int topo;
} Pilha;

// ----------------------
// Prototipos
// ----------------------
void inicializarFila(Fila *f);
int filaVazia(Fila *f);
int filaCheia(Fila *f);
void enfileirar(Fila *f, Peca nova);
Peca desenfileirar(Fila *f);
void exibirFila(Fila *f);

void inicializarPilha(Pilha *p);
int pilhaVazia(Pilha *p);
int pilhaCheia(Pilha *p);
void empilhar(Pilha *p, Peca nova);
Peca desempilhar(Pilha *p);
void exibirPilha(Pilha *p);

Peca gerarPeca();

void trocarTopo(Fila *f, Pilha *p);
void trocaMultipla(Fila *f, Pilha *p);

// ----------------------
// Funcao principal
// ----------------------
int main() {
    Fila fila;
    Pilha pilha;
    int opcao;
    int contadorID = 0;

    srand(time(NULL));

    inicializarFila(&fila);
    inicializarPilha(&pilha);

    // Preenche a fila inicial
    for (int i = 0; i < TAM_FILA; i++) {
        Peca nova = gerarPeca();
        nova.id = contadorID++;
        enfileirar(&fila, nova);
    }

    do {
        printf("\n-----------------------------------\n");
        printf("      ESTADO ATUAL DAS ESTRUTURAS\n");
        printf("-----------------------------------\n");
        printf("Fila de pecas: ");
        exibirFila(&fila);
        printf("Pilha de reserva (Topo -> Base): ");
        exibirPilha(&pilha);

        printf("\nOpcoes disponiveis:\n");
        printf("1 - Jogar peca da frente da fila\n");
        printf("2 - Enviar peca da fila para a pilha de reserva\n");
        printf("3 - Usar peca da pilha de reserva\n");
        printf("4 - Trocar peca da frente da fila com o topo da pilha\n");
        printf("5 - Trocar as 3 primeiras da fila com as 3 pecas da pilha\n");
        printf("0 - Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1: {
                if (!filaVazia(&fila)) {
                    Peca jogada = desenfileirar(&fila);
                    printf("\nPeca jogada: [%c %d]\n", jogada.nome, jogada.id);

                    // Mantem a fila cheia
                    Peca nova = gerarPeca();
                    nova.id = contadorID++;
                    enfileirar(&fila, nova);
                } else {
                    printf("\nA fila esta vazia!\n");
                }
                break;
            }

            case 2: {
                if (filaVazia(&fila)) {
                    printf("\nNao ha peca para reservar!\n");
                    break;
                }
                if (pilhaCheia(&pilha)) {
                    printf("\nA pilha esta cheia!\n");
                    break;
                }

                Peca reservada = desenfileirar(&fila);
                empilhar(&pilha, reservada);
                printf("\nPeca reservada: [%c %d]\n", reservada.nome, reservada.id);

                Peca nova = gerarPeca();
                nova.id = contadorID++;
                enfileirar(&fila, nova);
                break;
            }

            case 3: {
                if (pilhaVazia(&pilha)) {
                    printf("\nNao ha pecas na pilha!\n");
                    break;
                }
                Peca usada = desempilhar(&pilha);
                printf("\nPeca usada: [%c %d]\n", usada.nome, usada.id);
                break;
            }

            case 4: {
                trocarTopo(&fila, &pilha);
                break;
            }

            case 5: {
                trocaMultipla(&fila, &pilha);
                break;
            }

            case 0:
                printf("\nEncerrando o programa...\n");
                break;

            default:
                printf("\nOpcao invalida!\n");
        }

    } while (opcao != 0);

    return 0;
}

// ----------------------
// Funcoes da fila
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

// ----------------------
// Funcoes da pilha
// ----------------------
void inicializarPilha(Pilha *p) {
    p->topo = -1;
}

int pilhaVazia(Pilha *p) {
    return (p->topo == -1);
}

int pilhaCheia(Pilha *p) {
    return (p->topo == TAM_PILHA - 1);
}

void empilhar(Pilha *p, Peca nova) {
    if (pilhaCheia(p)) return;
    p->topo++;
    p->elementos[p->topo] = nova;
}

Peca desempilhar(Pilha *p) {
    Peca removida = {'-', -1};
    if (pilhaVazia(p)) return removida;
    removida = p->elementos[p->topo];
    p->topo--;
    return removida;
}

void exibirPilha(Pilha *p) {
    if (pilhaVazia(p)) {
        printf("[vazia]\n");
        return;
    }
    for (int i = p->topo; i >= 0; i--) {
        printf("[%c %d] ", p->elementos[i].nome, p->elementos[i].id);
    }
    printf("\n");
}

// ----------------------
// Geracao de peca
// ----------------------
Peca gerarPeca() {
    Peca p;
    char tipos[] = {'I', 'O', 'T', 'L'};
    p.nome = tipos[rand() % 4];
    p.id = -1;
    return p;
}

// ----------------------
// Troca entre topo da pilha e frente da fila
// ----------------------
void trocarTopo(Fila *f, Pilha *p) {
    if (filaVazia(f) || pilhaVazia(p)) {
        printf("\nNao e possivel trocar! Estruturas vazias.\n");
        return;
    }
    int indiceFrente = f->inicio;
    Peca temp = f->elementos[indiceFrente];
    f->elementos[indiceFrente] = p->elementos[p->topo];
    p->elementos[p->topo] = temp;

    printf("\nTroca simples realizada entre fila e pilha!\n");
}

// ----------------------
// Troca multipla de 3 pecas
// ----------------------
void trocaMultipla(Fila *f, Pilha *p) {
    if (f->total < 3 || p->topo < 2) {
        printf("\nNao ha pecas suficientes para troca multipla!\n");
        return;
    }

    int indice = f->inicio;
    for (int i = 0; i < 3; i++) {
        Peca temp = f->elementos[(indice + i) % TAM_FILA];
        f->elementos[(indice + i) % TAM_FILA] = p->elementos[p->topo - i];
        p->elementos[p->topo - i] = temp;
    }

    printf("\nTroca multipla realizada entre as 3 primeiras pecas!\n");
}
