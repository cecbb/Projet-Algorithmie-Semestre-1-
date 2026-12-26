CC = gcc
CFLAGS = -Wall -Wextra
OBJ = main.o interface.o caisse.o boisson.o stats.o
HEADERS = $(wildcard *.h)

all: distributeur

distributeur: $(OBJ)
	$(CC) $(CFLAGS) -o distributeur $(OBJ)

%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f *.o distributeur