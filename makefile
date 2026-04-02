# Compilateur
CC = gcc

# Options de compilation : warnings + norme ANSI + debug
CFLAGS = -Wall -ansi -g

# Librairie graphique MLV
LDFLAGS = -lMLV

# Dossier de sortie des objets
ODIR = out

# Liste des fichiers objets
OBJ = $(ODIR)/main.o \
      $(ODIR)/graphique.o \
      $(ODIR)/sudoku.o \
      $(ODIR)/in_out.o \
      $(ODIR)/utils.o

# Cible par défaut
all: sudoku

# Création de l’exécutable final
sudoku: $(OBJ)
	$(CC) $(OBJ) $(LDFLAGS) -o sudoku

# Compilation générique des .c vers out/.o
$(ODIR)/%.o: %.c
	mkdir -p $(ODIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Supprimer objets et exécutable
clean:
	rm -rf $(ODIR) sudoku
