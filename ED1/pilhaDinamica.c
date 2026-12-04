#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct pilha {
    int *vetor;
    int topo;
    int capacidade;
} Pilha;

Pilha pi;

void inserir(int p);
int remover();
void imprimir();
int verificarCheia();
int verificarVazia();
void inicializar(int capacidade);
void liberarMemoria();

void inicializar(int capacidade) {
    if (pi.vetor != NULL) {
        free(pi.vetor);
    }
    pi.vetor = (int *) malloc(capacidade * sizeof(int));
    if (pi.vetor == NULL) {
        printf("Erro ao alocar memoria!\n");
        exit(1);
    }
    pi.topo = -1;
    pi.capacidade = capacidade;
}

void liberarMemoria() {
    if (pi.vetor != NULL) {
        free(pi.vetor);
        pi.vetor = NULL;
    }
    pi.topo = -1;
    pi.capacidade = 0;
}

void inserir(int p) {
    if (!verificarCheia()) {
        pi.topo++;
        pi.vetor[pi.topo] = p;
    } else {
        printf("Nao eh possivel inserir elemento na pilha pois ela estah cheia\n");
    }
}

int remover() {
    if (!verificarVazia()) {
        int aux = pi.vetor[pi.topo];
        pi.topo--;
        return aux;
    } else {
        printf("A pilha estah vazia.\n");
        return 0;
    }
}

void imprimir() {
    if (!verificarVazia()) {
        for (int i = pi.topo; i >= 0; i--) {
            printf("%d ", pi.vetor[i]);
        }
    } else {
        printf("A pilha estah vazia.\n");
    }
}

int verificarCheia() {
    return (pi.topo == pi.capacidade - 1);
}

int verificarVazia() {
    return (pi.topo == -1);
}

int numeroAleatorio(int low, int high) {
    double d = (double) rand() / ((double) RAND_MAX + 1.0);
    int k = (int)(d * (high - low + 1));
    return low + k;
}

int obterDado(int limite) {
    return numeroAleatorio(0, limite);
}

void exibirDado(int p) {
    printf("\nElemento: %i", p);
}

int main(int argc, char *argv[]) {
    int opcao, p, i, quantidade;
    double start, finish, elapsed;

    pi.vetor = NULL;
    srand(time(NULL));

    printf("Digite a quantidade de elementos para testar: ");
    scanf("%d", &quantidade);

    if (quantidade <= 0) {
        printf("Quantidade invalida.\n");
        return 1;
    }

    inicializar(quantidade);

    do {
        printf("\n     MENU");
        printf("\n1. Inserir %d elementos na pilha", quantidade);
        printf("\n2. Remover %d elementos na pilha", quantidade);
        printf("\n3. Imprimir a pilha");
        printf("\n4. Inicializar pilha");
        printf("\n5. Sair");
        printf("\nDigite a opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                inicializar(quantidade);
                start = (double) clock();
                for (i = 0; i < quantidade; i++) {
                    p = obterDado(quantidade);
                    inserir(p);
                    exibirDado(p);
                }
                finish = (double) clock();
                elapsed = finish - start;
                printf("\nForam utilizados %.2f clocks", elapsed);
                break;

            case 2:
                inicializar(quantidade);
                for (i = 0; i < quantidade; i++) {
                    p = obterDado(quantidade);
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
                inicializar(quantidade);
                for (i = 0; i < quantidade; i++) {
                    p = obterDado(quantidade);
                    inserir(p);
                }
                start = (double) clock();
                imprimir();
                finish = (double) clock();
                elapsed = finish - start;
                printf("\nForam utilizados %.2f clocks", elapsed);
                break;

            case 4:
                inicializar(quantidade);
                printf("\nPilha reinicializada.");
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
