#include <stdio.h>
#include <stdlib.h>

typedef struct No {
    int dado;
    struct No *prox;
} No;

typedef struct No *p_no;

p_no criar_lista() {
    return NULL;
}

p_no inserir_inicio(p_no lista, int valor) {
    p_no novo = malloc(sizeof(No));
    novo->dado = valor;
    novo->prox = lista;
    return novo;
}

p_no inserir_final(p_no lista, int valor) {
    p_no novo = malloc(sizeof(No));
    novo->dado = valor;
    novo->prox = NULL;

    if (lista == NULL) {
        return novo;
    }

    p_no atual = lista;

    while (atual->prox != NULL) {
        atual = atual->prox;
    }

    atual->prox = novo;

    return lista;
}

p_no inserir_meio(p_no lista, int valor, int indice) {
    if (indice == 0) {
        p_no novo = malloc(sizeof(No));
        novo->dado = valor;
        novo->prox = lista;
        return novo;
    }

    p_no atual = lista;
    int i = 0;

    while (atual != NULL && i < indice - 1) {
        atual = atual->prox;
        i++;
    }

    if (atual == NULL) {
        printf("ERRO: Indice invalido!\n");
        return lista;
    }

    p_no novo = malloc(sizeof(No));
    novo->dado = valor;
    novo->prox = atual->prox;
    atual->prox = novo;

    return lista;
}

void imprimir(p_no lista) {
    for (p_no atual = lista; atual != NULL; atual = atual->prox) {
        printf("%d\n", atual->dado);
    }
}

p_no apagar_elemento(p_no lista, int valor) {
    while (lista != NULL && lista->dado == valor) {
        p_no removido = lista;
        lista = lista->prox;
        free(removido);
    }
    
    p_no atual = lista;
    while (atual->prox != NULL) {
        if (atual->prox->dado == valor) {
            p_no removido = atual->prox;
            atual->prox = removido->prox;
            free(removido);
        } else {
            atual = atual->prox;
        }
    }
    
    return lista;
}

p_no apagar_lista(p_no lista) {
    while (lista != NULL) {
        p_no removido = lista;
        lista = lista->prox;
        free(removido);
    }

    return lista;
}

int main() {
    int loop = 1;
    int opcao;
    int v;
    int i;
    p_no lista = criar_lista();

    while (loop) {
        printf("0 - Sair\n");
        printf("1 - InserirIN\n");
        printf("2 - InserirFI\n");
        printf("3 - InserirMe\n");
        printf("4 - Imprimir\n");
        printf("5 - ApagarElemento\n");
        printf("6 - ApagarLista\n");
        printf("Digite o numero para escolher: ");
        scanf("%d", &opcao);

        switch(opcao) {
            case 0:
                printf("Encerrando...\n");
                loop = 0;
                break;
            
            case 1:
                printf("Digite o valor: ");
                scanf("%d", &v);
                lista = inserir_inicio(lista, v);
                break;
            
            case 2:
                printf("Digite o valor: ");
                scanf("%d", &v);
                lista = inserir_final(lista, v);
                break;
            
            case 3:
                printf("Digite o valor: ");
                scanf("%d", &v);
                printf("Digite o indice: ");
                scanf("%d", &i);
                lista = inserir_meio(lista, v, i);
                break;
            case 4:
                imprimir(lista);
                break;
            case 5:
                printf("Digite o valor: ");
                scanf("%d", &v);
                printf("Apagando...");
                lista = apagar_elemento(lista, v);
                break;
            case 6:
                printf("Apagando...");
                lista = apagar_lista(lista);
                break;
            default:
                printf("Entrada invalida, tente novamente");
                break;
        }
        printf("\n");
    }

    return 0;
}