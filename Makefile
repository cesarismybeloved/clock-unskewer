CC      ?= cc
CFLAGS  ?= -O2 -Wall -Wextra -Werror -std=c11
TARGET   = clock
SRC      = unskewer.c

# Termux (Android): o prefixo fica dentro do app, sem root
ifneq ($(wildcard /data/data/com.termux/files/usr),)
PREFIX ?= /data/data/com.termux/files/usr
endif
PREFIX ?= /usr/local
BINDIR  = $(PREFIX)/bin

# sobe até o diretório existente mais próximo e verifica se é gravável (ou root)
CAN_WRITE = d="$(DESTDIR)$(BINDIR)"; while [ ! -e "$$d" ]; do d=$$(dirname "$$d"); done; [ -w "$$d" ] || [ "$$(id -u)" -eq 0 ]

.PHONY: all install uninstall clean

all: $(TARGET) install

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $@ $<

install: $(TARGET)
	@if ! ( $(CAN_WRITE) ); then \
		echo "[WARN] Sem permissão para escrever em $(DESTDIR)$(BINDIR)"; \
		echo "       Use: sudo make install   ou   make PREFIX=$$HOME/.local install"; \
		exit 1; \
	fi
	install -d $(DESTDIR)$(BINDIR)
	install -m 755 $(TARGET) $(DESTDIR)$(BINDIR)/$(TARGET)

uninstall:
	@if ! ( $(CAN_WRITE) ); then \
		echo "[WARN] Sem permissão para remover de $(DESTDIR)$(BINDIR)"; \
		echo "       Use: sudo make uninstall"; \
		exit 1; \
	fi
	rm -f $(DESTDIR)$(BINDIR)/$(TARGET)

clean:
	rm -f $(TARGET)
