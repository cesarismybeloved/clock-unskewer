CC      ?= cc
CFLAGS  ?= -O2 -Wall -Wextra -std=c11
TARGET   = clock
SRC      = unskewer.c

# Termux (Android): o prefixo fica dentro do app, sem root
ifneq ($(wildcard /data/data/com.termux/files/usr),)
PREFIX ?= /data/data/com.termux/files/usr
endif
PREFIX ?= /usr/local
BINDIR  = $(PREFIX)/bin

.PHONY: all install uninstall clean

all: $(TARGET) install

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $@ $<

install: $(TARGET)
	install -d $(DESTDIR)$(BINDIR)
	install -m 755 $(TARGET) $(DESTDIR)$(BINDIR)/$(TARGET)

uninstall:
	rm -f $(DESTDIR)$(BINDIR)/$(TARGET)

clean:
	rm -f $(TARGET)
