#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct lista {
    int *vetor;
    int ultimo;
    int capacidade;
} Lista;

Lista l;

void inserir(int p);
int remover();
void imprimir();
int verificarCheia();
int verificarVazia();
void inicializar(int capacidade);
void liberarMemoria();

void inicializar(int capacidade) {
    if (l.vetor != NULL) {
        free(l.vetor);
    }
    l.vetor = (int *) malloc(capacidade * sizeof(int));
    if (l.vetor == NULL) {
        printf("Erro ao alocar memoria!\n");
        exit(1);
    }
    l.ultimo = 0;
    l.capacidade = capacidade;
}

void liberarMemoria() {
    if (l.vetor != NULL) {
        free(l.vetor);
        l.vetor = NULL;
    }
    l.ultimo = 0;
    l.capacidade = 0;
}

void inserir(int p) {
    if (!verificarCheia()) {
        l.vetor[l.ultimo] = p;
        l.ultimo++;
    } else {
        printf("Nao eh possivel inserir elemento na lista pois ela estah cheia\n");
    }
}

int remover() {
    if (!verificarVazia()) {
        int aux = l.vetor[0];
        for (int i = 0; i < l.ultimo - 1; i++) {
            l.vetor[i] = l.vetor[i + 1];
        }
        l.ultimo--;
        return aux;
    } else {
        printf("A lista estah vazia.\n");
        return 0;
    }
}

void imprimir() {
    if (!verificarVazia()) {
        for (int i = 0; i < l.ultimo; i++) {
            printf("%d ", l.vetor[i]);
        }
    } else {
        printf("A lista estah vazia.\n");
    }
}

int verificarCheia() {
    return (l.ultimo == l.capacidade);
}

int verificarVazia() {
    return (l.ultimo == 0);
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

    l.vetor = NULL;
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
        printf("\n1. Inserir %d elementos na lista", quantidade);
        printf("\n2. Remover %d elementos na lista", quantidade);
        printf("\n3. Imprimir a lista");
        printf("\n4. Inicializar lista");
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
