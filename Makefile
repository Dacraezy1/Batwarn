PREFIX = /usr/local
CC     = cc
CFLAGS = -std=c11 -Os -Wall -Wextra -pedantic

all: batwarn

config.h:
	cp config.def.h $@

batwarn: batwarn.c config.h
	$(CC) $(CFLAGS) -o $@ batwarn.c $(LDFLAGS)

clean:
	rm -f batwarn

install: batwarn
	install -Dm755 batwarn $(DESTDIR)$(PREFIX)/bin/batwarn

uninstall:
	rm -f $(DESTDIR)$(PREFIX)/bin/batwarn

.PHONY: all clean install uninstall
