# Trabalho 2 - Tabela Hash com SDL3

Laboratório de Programação II - UFGD

Tabela hash com encadeamento (cada balde é uma lista dinâmica), com inserção e remoção animadas usando SDL3.

## Compilar

Precisa do MinGW (WinLibs) e do SDL3 3.2.20 (pacote VC) descompactado em `C:\Users\Notebook\Documents\SDL_libs\SDL3-3.2.20`.
Se estiver em outra pasta, trocar os caminhos no `.vscode/tasks.json` e no `.vscode/c_cpp_properties.json`.

Abrir a pasta no VS Code e apertar F5, ou pelo terminal:

```
gcc -g src/main.c src/hash.c -o tabela_hash.exe -I C:/Users/Notebook/Documents/SDL_libs/SDL3-3.2.20/include -L C:/Users/Notebook/Documents/SDL_libs/SDL3-3.2.20/lib/x64 -lSDL3
```

O `SDL3.dll` precisa estar na mesma pasta do `tabela_hash.exe`.

O relatório está em `Relatorio_T2_TabelaHash.pdf`.

## Usar

- digitar um número
- `I` insere, `R` remove
- `P` salva um print da tela
- `ESC` sai
