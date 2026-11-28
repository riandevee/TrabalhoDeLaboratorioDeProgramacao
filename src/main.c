#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <stdlib.h>
#include <string.h>
#include "hash.h"

int main(int argc, char *argv[])
{
    SDL_Event evento;
    int i, n, rodando = 1;

    SDL_Init(SDL_INIT_VIDEO);
    SDL_CreateWindowAndRenderer("Trabalho 2 - Tabela Hash", 1000, 620, 0, &janela, &render);
    SDL_SetRenderScale(render, 2, 2);

    for (i = 0; i < M; i++)
        tabela[i] = NULL;

    while (rodando == 1) {
        while (SDL_PollEvent(&evento)) {
            if (evento.type == SDL_EVENT_QUIT)
                rodando = 0;

            if (evento.type == SDL_EVENT_KEY_DOWN) {
                n = strlen(digitado);
                if (evento.key.key >= SDLK_0 && evento.key.key <= SDLK_9 && n < 3) {
                    digitado[n] = '0' + (evento.key.key - SDLK_0);
                    digitado[n + 1] = '\0';
                }
                if (evento.key.key >= SDLK_KP_1 && evento.key.key <= SDLK_KP_9 && n < 3) {
                    digitado[n] = '1' + (evento.key.key - SDLK_KP_1);
                    digitado[n + 1] = '\0';
                }
                if (evento.key.key == SDLK_KP_0 && n < 3) {
                    digitado[n] = '0';
                    digitado[n + 1] = '\0';
                }
                if (evento.key.key == SDLK_BACKSPACE && n > 0)
                    digitado[n - 1] = '\0';
                if (evento.key.key == SDLK_I && n > 0) {
                    inserir(atoi(digitado));
                    digitado[0] = '\0';
                }
                if (evento.key.key == SDLK_R && n > 0) {
                    remover(atoi(digitado));
                    digitado[0] = '\0';
                }
                if (evento.key.key == SDLK_P)
                    tirar_print = 1;
                if (evento.key.key == SDLK_ESCAPE)
                    rodando = 0;
            }
        }
        desenhar();
        SDL_Delay(16);
    }

    liberar_tabela();

    SDL_DestroyRenderer(render);
    SDL_DestroyWindow(janela);
    SDL_Quit();
    return 0;
}
