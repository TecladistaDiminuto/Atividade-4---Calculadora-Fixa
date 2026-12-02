#ifndef PILHA_H
#define PILHA_H

typedef struct Pilha Pilha;

Pilha *pilha_criar(void);
void pilha_destruir(Pilha *p);

int pilha_vazia(const Pilha *p);

int pilha_empilhar(Pilha *p, int valor);
int pilha_desempilhar(Pilha *p, int *valor);
int pilha_topo(const Pilha *p, int *valor);

#endif
