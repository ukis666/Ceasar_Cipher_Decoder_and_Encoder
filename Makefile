CC = gcc
CFLAGS = -Wall -Wextra -pedantic -std=c11
TARGET = sifreleyici
SRC = sifreleyicim/sifreleyicim1/sifreleyici.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC)

clean:
	rm -f $(TARGET)

.PHONY: all clean
