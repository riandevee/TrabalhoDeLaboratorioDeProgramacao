#ifndef HASH_H
#define HASH_H

#include <SDL3/SDL.h>

#define M 7

typedef struct no {
    int dado;
    struct no *prox;
} tno;

typedef tno *tlista;

extern tlista tabela[M];
extern SDL_Window *janela;
extern SDL_Renderer *render;
extern char digitado[10];
extern int tirar_print;

int hash(int chave);
void desenhar();
void inserir(int chave);
void remover(int chave);
void liberar_tabela();

#endif
