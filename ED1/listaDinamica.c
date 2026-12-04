#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_VALOR 50000

typedef struct No {
    int dado;
    struct No *prox;
} No;

typedef struct lista {
    No *inicio;
    int tamanhoAtual;
} Lista;

Lista l;

void inicializar();
void liberarMemoria();
int verificarVazia();
int numeroAleatorio(int low, int high);
int obterDado();
void exibirDado(int p);
void inserir(int p);
int remover();
void imprimir();

void inicializar() {
    liberarMemoria();
    l.inicio = NULL;
    l.tamanhoAtual = 0;
}

void liberarMemoria() {
    No *atual = l.inicio;
    No *proximo;
    while (atual != NULL) {
        proximo = atual->prox;
        free(atual);
        atual = proximo;
    }
    l.inicio = NULL;
    l.tamanhoAtual = 0;
}

int verificarVazia() {
    return (l.inicio == NULL);
}

int numeroAleatorio(int low, int high) {
    if (high <= low) return low;
    double d = (double) rand() / ((double) RAND_MAX + 1.0);
    int k = (int)(d * (high - low + 1));
    return low + k;
}

int obterDado() {
    return numeroAleatorio(0, MAX_VALOR);
}

void exibirDado(int p) {
    printf("\nElemento: %i", p);
}

void inserir(int p) {
    No *novo = (No *) malloc(sizeof(No));
    if (novo == NULL) {
        printf("Erro ao alocar memoria!\n");
        return;
    }
    novo->dado = p;
    novo->prox = NULL;

    // Sorteia uma posicao valida entre 0 e l.tamanhoAtual
    int pos = numeroAleatorio(0, l.tamanhoAtual);

    if (pos == 0) {
        novo->prox = l.inicio;
        l.inicio = novo;
    } else {
        No *atual = l.inicio;
        for (int i = 0; i < pos - 1; i++) {
            atual = atual->prox;
        }
        novo->prox = atual->prox;
        atual->prox = novo;
    }

    l.tamanhoAtual++;
}

int remover() {
    if (!verificarVazia()) {
        int pos = numeroAleatorio(0, l.tamanhoAtual - 1);
        No *removido;
        int aux;

        if (pos == 0) {
            removido = l.inicio;
            aux = removido->dado;
            l.inicio = removido->prox;
        } else {
            No *atual = l.inicio;
            for (int i = 0; i < pos - 1; i++) {
                atual = atual->prox;
            }
            removido = atual->prox;
            aux = removido->dado;
            atual->prox = removido->prox;
        }

        free(removido);
        l.tamanhoAtual--;
        return aux;
    } else {
        printf("A lista estah vazia.\n");
        return 0;
    }
}

void imprimir() {
    if (!verificarVazia()) {
        No *atual = l.inicio;
        while (atual != NULL) {
            printf("%d ", atual->dado);
            atual = atual->prox;
        }
    } else {
        printf("A lista estah vazia.\n");
    }
}

int main(int argc, char *argv[]) {
    int opcao, p, i, quantidade;
    double start, finish, elapsed;

    l.inicio = NULL;
    l.tamanhoAtual = 0;
    srand(time(NULL));

    printf("Digite a quantidade de elementos para testar: ");
    scanf("%d", &quantidade);

    if (quantidade <= 0) {
        printf("Quantidade invalida.\n");
        return 1;
    }

    inicializar();

    do {
        printf("\n     MENU");
        printf("\n1. Inserir %d elementos na lista", quantidade);
        printf("\n2. Remover %d elementos na lista", quantidade);
        printf("\n3. Imprimir a lista");
        printf("\n4. Inicializar lista");
        printf("\n5. Sair");
        printf("\nDigite a opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                inicializar();
                start = (double) clock();
                for (i = 0; i < quantidade; i++) {
                    p = obterDado();
                    inserir(p);
                    exibirDado(p);
                }
                finish = (double) clock();
                elapsed = finish - start;
                printf("\nForam utilizados %.2f clocks", elapsed);
                break;

            case 2:
                inicializar();
                for (i = 0; i < quantidade; i++) {
                    p = obterDado();
                    inserir(p);
                }
                start = (double) clock();
                for (i = 0; i < quantidade; i++) {
                    p = remover();
                    exibirDado(p);
                }
                finish = (double) clock();
                elapsed = finish - start;
                printf("\nForam utilizados %.2f clocks", elapsed);
                break;

            case 3:
                inicializar();
                for (i = 0; i < quantidade; i++) {
                    p = obterDado();
                    inserir(p);
                }
                start = (double) clock();
                imprimir();
                finish = (double) clock();
                elapsed = finish - start;
                printf("\nForam utilizados %.2f clocks", elapsed);
                break;

            case 4:
                inicializar();
                printf("\nLista reinicializada.");
                break;

            case 5:
                liberarMemoria();
                printf("\nMemoria liberada. Encerrando o programa...\n");
                break;

            default:
                printf("\nOpcao invalida. Escolha um numero de 1 a 5.");
        }

    } while (opcao != 5);

    return 0;
}
