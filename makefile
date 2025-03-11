# Définir le compilateur
CC = g++

# Définir les options de compilation : utilisation du standard C++11
CFLAGS = -std=c++11 -Wall -Iinclude -Isrc/txt

# Fichiers sources
SRC = $(wildcard src/core/*.cpp) $(wildcard src/txt/*.cpp)

# Fichiers objets
OBJ = $(SRC:.cpp=.o)

# Nom du fichier exécutable
BIN = bin/game

# Règle de création de l'exécutable
$(BIN): $(OBJ)
	$(CC) $(OBJ) -o $(BIN)

# Règle pour compiler les fichiers .cpp en fichiers .o
%.o: %.cpp
	$(CC) $(CFLAGS) -c $< -o $@

# Règle pour nettoyer les fichiers objets et l'exécutable
clean:
	rm -f $(OBJ) $(BIN)

# Règle pour lancer le programme
run:
	./$(BIN)







