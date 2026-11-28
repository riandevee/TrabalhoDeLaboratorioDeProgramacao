#ifndef HASH_H
#define HASH_H

#define TAM 8

typedef struct no {
    int dado;
    struct no *prox;
} tno;

typedef tno *tlista;

typedef struct {
    tlista H[TAM];
} ttabela;

int f(int x);
tlista inserir_inicio(tlista L, int v);
tlista remover_valor(tlista L, int v);
int posicao(tlista L, int v);

ttabela *criar_tabela();
int buscar(ttabela *t, int chave);
int inserir(ttabela *t, int chave);
int remover(ttabela *t, int chave);
void liberar_tabela(ttabela *t);

#endif
