CC         ?= cc
CFLAGS     ?= -Wall -O2
LDFLAGS    = -static
PREFIX   ?= /usr/srcbox
TARGET     = bname
SRC        = bname.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(LDFLAGS) $(SRC) -o $(TARGET)

install: $(TARGET)
	install -m 755 $(TARGET) $(DESTDIR)$(PREFIX)/bin/$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all clean install
