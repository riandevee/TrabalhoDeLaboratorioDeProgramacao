#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <stdlib.h>
#include <string.h>
#include "hash.h"
#include "tela.h"

int main(int argc, char *argv[])
{
    SDL_Event evento;
    ttabela *tabela;
    int n, rodando = 1;

    tabela = criar_tabela();
    if (tabela == NULL)
        return 1;

    iniciar_tela();

    while (rodando == 1) {
        while (SDL_PollEvent(&evento)) {
            if (evento.type == SDL_EVENT_QUIT)
                rodando = 0;

            if (evento.type == SDL_EVENT_KEY_DOWN) {
                n = strlen(digitado);
                if (evento.key.key >= SDLK_0 && evento.key.key <= SDLK_9 && n < 4) {
                    digitado[n] = '0' + (evento.key.key - SDLK_0);
                    digitado[n + 1] = '\0';
                }
                if (evento.key.key >= SDLK_KP_1 && evento.key.key <= SDLK_KP_9 && n < 4) {
                    digitado[n] = '1' + (evento.key.key - SDLK_KP_1);
                    digitado[n + 1] = '\0';
                }
                if (evento.key.key == SDLK_KP_0 && n < 4) {
                    digitado[n] = '0';
                    digitado[n + 1] = '\0';
                }
                if (evento.key.key == SDLK_BACKSPACE && n > 0)
                    digitado[n - 1] = '\0';
                if (evento.key.key == SDLK_I && n > 0) {
                    animar_insercao(tabela, atoi(digitado));
                    digitado[0] = '\0';
                }
                if (evento.key.key == SDLK_R && n > 0) {
                    animar_remocao(tabela, atoi(digitado));
                    digitado[0] = '\0';
                }
                if (evento.key.key == SDLK_P)
                    tirar_print = 1;
                if (evento.key.key == SDLK_ESCAPE)
                    rodando = 0;
            }
        }
        desenhar(tabela);
        SDL_Delay(16);
    }

    liberar_tabela(tabela);
    fechar_tela();
    return 0;
}
