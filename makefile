# Nom du compilateur
CC = gcc

# Options de compilation (ex: -Wall pour warnings, -g pour debug)
CFLAGS = -Wall

# Nom de l'exécutable
EXEC = exe

# Fichiers sources et objets
SRCS = main.c
OBJS = $(SRCS:.c=.o)

# Règle par défaut
all: $(EXEC)

# Edition de liens
$(EXEC): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

# Compilation des fichiers .c en .o
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Nettoyage des fichiers
clean:
	rm -f *.o $(EXEC)
