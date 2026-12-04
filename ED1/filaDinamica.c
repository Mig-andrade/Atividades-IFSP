#include <stdio.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <stdlib.h>

#define MAX_VALOR 50001

typedef struct no {
    int dado;
    struct no *prox;
} No;

typedef struct fila {
    No *inicio;
    No *fim;
} Fila;

Fila f;

void inserir(int p);
int remover();
void imprimir();
int verificarCheia();
int verificarVazia();
void inicializar();

void inserir(int p) {
    if(!verificarCheia()) {
        No *novo = (No*) malloc(sizeof(No));
        if(novo == NULL) {
            printf("\nErro de alocacao de memoria!");
            return;
        }
        novo->dado = p;
        novo->prox = NULL;

        if(verificarVazia()) {
            f.inicio = novo;
        } else {
            f.fim->prox = novo;
        }
        f.fim = novo;
    } else {
        printf("\nNao eh possivel inserir elemento na fila pois a memoria estah cheia");
    }
}

int remover() {
    if(!verificarVazia()) {
        No *auxNo = f.inicio;
        int auxDado = auxNo->dado;

        f.inicio = f.inicio->prox;

        if(f.inicio == NULL) {
            f.fim = NULL;
        }

        free(auxNo);
        return auxDado;
    }
    else {
        printf("\nA fila estah vazia.");
        return 0;
    }
}

void imprimir() {
    No *atual = f.inicio;

    if(!verificarVazia()) {
        while(atual != NULL) {
            printf("%d ", atual->dado);
            atual = atual->prox;
        }
    }
    else {
        printf("\nA fila estah vazia.");
    }
}

int verificarCheia() {
    No *teste = (No*) malloc(sizeof(No));
    if(teste == NULL) {
        return 1;
    }
    free(teste);
    return 0;
}

int verificarVazia() {
    if(f.inicio == NULL)
        return 1;
    else
        return 0;
}

void inicializar() {
    No *atual = f.inicio;
    No *proximo;

    while(atual != NULL) {
        proximo = atual->prox;
        free(atual);
        atual = proximo;
    }

    f.inicio = NULL;
    f.fim = NULL;
}

int numeroAleatorio(int low, int high) {
    int k;
    double d;

    d = (double) rand() / ((double) RAND_MAX + 1);
    k = d * (high - low + 1);

    return low + k;
}

int obterDado() {
    return numeroAleatorio(0, tamanho);
}

void exibirDado(int p) {
    printf("\nElemento: %i", p);
}

double start, finish, elapsed;

int main(int argc, char *argv[]) {
    int opcao, p, i, quantidade;

    f.inicio = NULL;
    f.fim = NULL;

    printf("Digite a quantidade de elementos para testar: ");
    scanf("%d", &quantidade);

    do {
        printf("\n     MENU");
        printf("\n1. Inserir %d elementos na fila dinamica", quantidade);
        printf("\n2. Remover %d elementos na fila dinamica", quantidade);
        printf("\n3. Imprimir a fila dinamica");
        printf("\n4. Inicializar fila dinamica");
        printf("\n5. Sair");

        printf("\nDigite a opcao: ");
        scanf("%d", &opcao);

        switch(opcao) {

            case 1:
                inicializar();

                start = (double) clock();

                for(i = 0; i < quantidade; i++) {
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

                for(i = 0; i < quantidade; i++) {
                    p = obterDado();
                    inserir(p);
                }

                start = (double) clock();

                for(i = 0; i < quantidade; i++) {
                    p = remover();
                    exibirDado(p);
                }

                finish = (double) clock();
                elapsed = finish - start;

                printf("\nForam utilizados %.2f clocks", elapsed);
                break;

            case 3:
                inicializar();

                for(i = 0; i < quantidade; i++) {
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
                printf("\nFila inicializada e memoria liberada.");
                break;

            case 5:
                inicializar();
                printf("\nEncerrando o programa...");
                break;

            default:
                printf("\nOpcao invalida. Escolha um numero de 1 a 5.");
        }

    } while(opcao != 5);

    return 0;
}
