#ifndef TELA_H
#define TELA_H

#include "hash.h"

extern char digitado[10];
extern int tirar_print;

void iniciar_tela();
void desenhar(ttabela *t);
void animar_insercao(ttabela *t, int chave);
void animar_remocao(ttabela *t, int chave);
void fechar_tela();

#endif
