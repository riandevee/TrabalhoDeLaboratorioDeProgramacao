#include <stdio.h>
#include <stdlib.h>
#include "hash.h"

tlista tabela[M];
SDL_Window *janela;
SDL_Renderer *render;

int balde_marcado = -1;
tno *no_marcado = NULL;
int vermelho = 0;
int tem_novo = 0;
int novo_valor;
float novo_y;
char frase[100] = "Digite um numero e aperte I ou R";
char digitado[10] = "";
int tirar_print = 0;
int numero_print = 0;

int hash(int chave)
{
    return chave % M;
}

void desenhar()
{
    int i, x, y;
    char s[100];
    tno *p;
    SDL_FRect r;

    SDL_PumpEvents();

    SDL_SetRenderDrawColor(render, 0, 0, 0, 255);
    SDL_RenderClear(render);

    SDL_SetRenderDrawColor(render, 255, 255, 255, 255);
    SDL_RenderDebugText(render, 10, 8, "TABELA HASH   h(x) = x mod 7");

    for (i = 0; i < M; i++) {
        y = 30 + i * 32;

        SDL_SetRenderDrawColor(render, 255, 255, 255, 255);
        sprintf(s, "%d", i);
        SDL_RenderDebugText(render, 10, y + 6, s);

        if (i == balde_marcado)
            SDL_SetRenderDrawColor(render, 200, 200, 0, 255);
        else
            SDL_SetRenderDrawColor(render, 100, 100, 100, 255);
        r.x = 25;
        r.y = y;
        r.w = 30;
        r.h = 20;
        SDL_RenderFillRect(render, &r);

        x = 55;
        p = tabela[i];
        while (p != NULL) {
            SDL_SetRenderDrawColor(render, 255, 255, 255, 255);
            SDL_RenderLine(render, x, y + 10, x + 15, y + 10);
            SDL_RenderLine(render, x + 15, y + 10, x + 11, y + 6);
            SDL_RenderLine(render, x + 15, y + 10, x + 11, y + 14);

            if (p == no_marcado && vermelho == 1)
                SDL_SetRenderDrawColor(render, 200, 0, 0, 255);
            else if (p == no_marcado)
                SDL_SetRenderDrawColor(render, 200, 200, 0, 255);
            else
                SDL_SetRenderDrawColor(render, 0, 0, 200, 255);
            r.x = x + 15;
            r.y = y;
            r.w = 40;
            r.h = 20;
            SDL_RenderFillRect(render, &r);

            SDL_SetRenderDrawColor(render, 255, 255, 255, 255);
            sprintf(s, "%d", p->dado);
            SDL_RenderDebugText(render, x + 20, y + 6, s);

            x = x + 55;
            p = p->prox;
        }

        SDL_SetRenderDrawColor(render, 255, 255, 255, 255);
        SDL_RenderLine(render, x, y + 10, x + 10, y + 10);
        SDL_RenderDebugText(render, x + 13, y + 6, "NULL");
    }

    if (tem_novo == 1) {
        SDL_SetRenderDrawColor(render, 0, 150, 0, 255);
        r.x = 70;
        r.y = novo_y;
        r.w = 40;
        r.h = 20;
        SDL_RenderFillRect(render, &r);
        SDL_SetRenderDrawColor(render, 255, 255, 255, 255);
        sprintf(s, "%d", novo_valor);
        SDL_RenderDebugText(render, 75, novo_y + 6, s);
    }

    SDL_SetRenderDrawColor(render, 255, 255, 255, 255);
    sprintf(s, "Numero: %s", digitado);
    SDL_RenderDebugText(render, 10, 262, s);
    SDL_SetRenderDrawColor(render, 255, 255, 0, 255);
    SDL_RenderDebugText(render, 10, 278, frase);
    SDL_SetRenderDrawColor(render, 150, 150, 150, 255);
    SDL_RenderDebugText(render, 10, 296, "I = inserir  R = remover  P = print  ESC = sair");

    if (tirar_print == 1) {
        SDL_Surface *imagem = SDL_RenderReadPixels(render, NULL);
        numero_print++;
        sprintf(s, "print%d.bmp", numero_print);
        SDL_SaveBMP(imagem, s);
        SDL_DestroySurface(imagem);
        tirar_print = 0;
    }

    SDL_RenderPresent(render);
}

void inserir(int chave)
{
    int i = hash(chave);
    tno *atual;
    tno *novo;

    balde_marcado = i;
    sprintf(frase, "Inserir %d: h(%d) = %d mod 7 = %d", chave, chave, chave, i);
    desenhar();
    SDL_Delay(1000);

    atual = tabela[i];
    while (atual != NULL) {
        no_marcado = atual;
        sprintf(frase, "Comparando %d com %d", atual->dado, chave);
        desenhar();
        SDL_Delay(700);
        if (atual->dado == chave) {
            vermelho = 1;
            sprintf(frase, "O %d ja esta na tabela", chave);
            desenhar();
            SDL_Delay(1000);
            vermelho = 0;
            no_marcado = NULL;
            balde_marcado = -1;
            return;
        }
        atual = atual->prox;
    }
    no_marcado = NULL;

    sprintf(frase, "Criando o no %d com malloc", chave);
    tem_novo = 1;
    novo_valor = chave;
    for (novo_y = 250; novo_y > 30 + i * 32; novo_y = novo_y - 4) {
        desenhar();
        SDL_Delay(15);
    }
    tem_novo = 0;

    novo = malloc(sizeof(tno));
    novo->dado = chave;
    novo->prox = tabela[i];
    tabela[i] = novo;

    no_marcado = novo;
    sprintf(frase, "%d inserido no inicio da lista %d", chave, i);
    desenhar();
    SDL_Delay(1000);
    no_marcado = NULL;
    balde_marcado = -1;
    printf("inserido %d no balde %d\n", chave, i);
}

void remover(int chave)
{
    int i = hash(chave);
    int k;
    tno *ant = NULL;
    tno *atual;

    balde_marcado = i;
    sprintf(frase, "Remover %d: h(%d) = %d mod 7 = %d", chave, chave, chave, i);
    desenhar();
    SDL_Delay(1000);

    atual = tabela[i];
    while (atual != NULL && atual->dado != chave) {
        no_marcado = atual;
        sprintf(frase, "Comparando %d com %d", atual->dado, chave);
        desenhar();
        SDL_Delay(700);
        ant = atual;
        atual = atual->prox;
    }

    if (atual == NULL) {
        no_marcado = NULL;
        sprintf(frase, "O %d nao esta na tabela", chave);
        desenhar();
        SDL_Delay(1000);
        balde_marcado = -1;
        return;
    }

    no_marcado = atual;
    vermelho = 1;
    sprintf(frase, "Achou o %d, vai ser removido", chave);
    desenhar();
    SDL_Delay(1000);

    for (k = 0; k < 3; k++) {
        no_marcado = NULL;
        desenhar();
        SDL_Delay(200);
        no_marcado = atual;
        desenhar();
        SDL_Delay(200);
    }

    if (ant == NULL)
        tabela[i] = atual->prox;
    else
        ant->prox = atual->prox;
    free(atual);

    vermelho = 0;
    no_marcado = NULL;
    sprintf(frase, "%d removido da lista %d", chave, i);
    desenhar();
    SDL_Delay(1000);
    balde_marcado = -1;
    printf("removido %d do balde %d\n", chave, i);
}

void liberar_tabela()
{
    int i;
    tno *p;

    for (i = 0; i < M; i++) {
        while (tabela[i] != NULL) {
            p = tabela[i];
            tabela[i] = tabela[i]->prox;
            free(p);
        }
    }
}
