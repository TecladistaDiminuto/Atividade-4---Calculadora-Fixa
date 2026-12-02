#include <stdlib.h>
#include "pilha.h"

typedef struct No {
    int valor;
    struct No *prox;
} No;

struct Pilha {
    No *topo;
};

Pilha *pilha_criar(void) {
    Pilha *p = (Pilha *) malloc(sizeof(Pilha));
    if (p == NULL) {
        return NULL;
    }
    p->topo = NULL;
    return p;
}

void pilha_destruir(Pilha *p) {
    No *atual = p->topo;
    while (atual != NULL) {
        No *proximo = atual->prox;
        free(atual);
        atual = proximo;
    }
    free(p);
}

int pilha_vazia(const Pilha *p) {
    return p->topo == NULL;
}

int pilha_empilhar(Pilha *p, int valor) {
    No *novo = (No *) malloc(sizeof(No));
    if (novo == NULL) {
        return 0;
    }
    novo->valor = valor;
    novo->prox = p->topo;
    p->topo = novo;
    return 1;
}

int pilha_desempilhar(Pilha *p, int *valor) {
    No *removido;

    if (p->topo == NULL) {
        return 0;
    }
    removido = p->topo;
    *valor = removido->valor;
    p->topo = removido->prox;
    free(removido);
    return 1;
}

int pilha_topo(const Pilha *p, int *valor) {
    if (p->topo == NULL) {
        return 0;
    }
    *valor = p->topo->valor;
    return 1;
}
