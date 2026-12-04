#include <stdlib.h>
#include "hash.h"

int f(int x)
{
    return (5 * x) % TAM;
}

tlista inserir_inicio(tlista L, int v)
{
    tno *novo = malloc(sizeof(tno));

    if (novo == NULL)
        return L;
    novo->dado = v;
    novo->prox = L;
    return novo; // O(1)
}

tlista remover_valor(tlista L, int v)
{
    tno *ant = NULL;
    tno *atual = L;

    while (atual != NULL && atual->dado != v) {
        ant = atual;
        atual = atual->prox;
    }

    if (atual == NULL)
        return L;

    if (ant == NULL)
        L = atual->prox;
    else
        ant->prox = atual->prox;
    free(atual);
    return L;
}

int posicao(tlista L, int v)
{
    tno *p = L;
    int n = 1;

    while (p != NULL) {
        if (p->dado == v)
            return n;
        n = n + 1;
        p = p->prox;
    }
    return 0;
}

ttabela *criar_tabela()
{
    int i;
    ttabela *t = malloc(sizeof(ttabela));

    if (t == NULL)
        return NULL;
    for (i = 0; i < TAM; i++)
        t->H[i] = NULL;
    return t;
}

int buscar(ttabela *t, int chave)
{
    int i = f(chave);
    return posicao(t->H[i], chave);
}

int inserir(ttabela *t, int chave)
{
    int i = f(chave);

    if (buscar(t, chave) != 0)
        return 0;
    t->H[i] = inserir_inicio(t->H[i], chave);
    return buscar(t, chave) != 0;
}

int remover(ttabela *t, int chave)
{
    int i = f(chave);

    if (buscar(t, chave) == 0)
        return 0;
    t->H[i] = remover_valor(t->H[i], chave);
    return 1;
}

void liberar_tabela(ttabela *t)
{
    int i;
    tno *p;

    for (i = 0; i < TAM; i++) {
        while (t->H[i] != NULL) {
            p = t->H[i];
            t->H[i] = t->H[i]->prox;
            free(p);
        }
    }
    free(t);
}
