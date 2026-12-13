PREFIX ?= /usr/local
CFLAGS ?= -O2 -Wall -Wextra

grayscale: grayscale.c
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) -o $@ $< -framework MediaAccessibility $(LDLIBS)

install: grayscale
	install -d $(DESTDIR)$(PREFIX)/bin
	install -m 755 grayscale $(DESTDIR)$(PREFIX)/bin/grayscale

clean:
	rm -f grayscale

.PHONY: install clean
