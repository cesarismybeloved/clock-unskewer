Well, I won't elaborate too much:

**This program simply adjusts the timing of files/folders and their subdirectories, and of course it's very cool(because I created it)**

#


## Dependências

| Dependência | Versão mínima | Para que serve | Como instalar |
|---|---|---|---|
| Compilador C (`cc`, `gcc` ou `clang`) | C11 | Compila o `unskewer.c` | Linux: `sudo apt install build-essential` · macOS: `xcode-select --install` · Termux: `pkg install clang` |
| `make` | GNU Make 3.81+ | Executa o Makefile | Linux: `sudo apt install make` · macOS: vem com Xcode · Termux: `pkg install make` |

Não há bibliotecas externas.
## No make
for gcc:
```gcc -O2 -Wall -Wextra -std=c11 -o clock unskewer.c```
for clang:
```clang -O2 -Wall -Wextra -std=c11 -o clock unskewer.c```
