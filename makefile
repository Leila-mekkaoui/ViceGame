# définir le compilateur
CC = g++

# options de compilation
CFLAGStxt = -std=c++11 -Wall -Iinclude -Isrc/txt
CFLAGSsdl = -Wall -I/usr/include/SDL2 -D_REENTRANT
LDFLAGSsdl = -lSDL2 -lSDL2_image

# fichiers sources
SRCtxt = $(wildcard src/core/*.cpp) $(wildcard src/txt/*.cpp)
SRCsdl = $(wildcard src/sdl/*.cpp) $(wildcard src/sdl2/*.cpp)


# fichiers objets
OBJtxt = $(SRCtxt:.cpp=.o)
OBJsdl = $(SRCsdl:.cpp=.o)


# noms des exécutables

BINtxt = bin/txt
BINsdl = bin/sdl


# création des dossiers bin si inexistants
bin:
	mkdir -p bin

# compilation des exécutables
$(BINtxt): $(OBJtxt) | bin
	$(CC) $(OBJtxt) -o $(BINtxt)

$(BINsdl): $(OBJsdl) | bin
	$(CC) -o $(BINsdl) $(OBJsdl) $(LDFLAGSsdl)


# compilation des fichiers cpp en fichiers objets
%.o: %.cpp
	$(CC) $(CFLAGStxt) -c $< -o $@

sdl/%.o: sdl/%.cpp
	$(CC) $(CFLAGSsdl) -c $< -o $@

sdl2/%.o: sdl2/%.cpp
	$(CC) $(CFLAGSsdl) -c $< -o $@


# nettoyage
clean:
	rm -f $(OBJtxt) $(OBJsdl) $(BINtxt) $(BINsdl)

# exécution
run-txt: $(BINtxt)
	./$(BINtxt)

run-sdl: $(BINsdl)
	./$(BINsdl)


# règle principale
all: $(BINtxt) $(BINsdl)



# règle pour src/core/mainCore.cpp


src/core/mainCore.o: src/core/mainCore.cpp
	$(CC) $(CFLAGStxt) -c src/core/mainCore.cpp -o src/core/mainCore.o

test: src/core/Player.o src/core/Map.o src/core/Jeu.o src/core/mainCore.o
	$(CC) src/core/Player.o src/core/Map.o src/core/Jeu.o src/core/mainCore.o -o bin/test

blabla: