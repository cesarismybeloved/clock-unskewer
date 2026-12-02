Well, I won't elaborate too much:

**This program simply adjusts the timing of files/folders and their subdirectories, and of course it's very cool(because I created it)**

#


## Dependências

| Dependência | Versão mínima | Para que serve | Como instalar |
|---|---|---|---|
| Compilador C (`cc`, `gcc` ou `clang`) | C11 | Compila o `unskewer.c` | Linux: `sudo apt install build-essential` · macOS: `xcode-select --install` · Termux: `pkg install clang` |
| `make` | GNU Make 3.81+ | Executa o Makefile | Linux: `sudo apt install make` · macOS: vem com Xcode · Termux: `pkg install make` |
| `install` (coreutils) | Qualquer | Copia o binário para o PATH | Já vem na maioria dos sistemas |
| libc com POSIX | POSIX.1-2008 | Fornece `nftw` e `utimensat` | Já vem com o sistema |

Não há bibliotecas externas.
