# Nom du compilateur
CC = gcc

# Options de compilation
CFLAGS = -Wall

# Nom de l'exécutable
EXEC = drone

# Fichiers sources et objets
SRCS = main.c fonctions.c affichage.c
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
	rm -f *.o $(EXEC) *.txt
