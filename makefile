# définir le compilateur
CC = g++

# options de compilation
CFLAGStxt = -std=c++11 -Wall -Iinclude -Isrc/txt
CFLAGSsdl = -Wall -I/usr/include/SDL2 -D_REENTRANT
LDFLAGSsdl = -lSDL2 -lSDL2_image

# fichiers sources
SRCtxt = $(wildcard src/core/*.cpp) $(wildcard src/txt/*.cpp)
SRCsdl = $(wildcard src/sdl/*.cpp) $(wildcard src/sdl2/*.cpp)
SRCtest = src/core/mainCore.cpp

# fichiers objets
OBJtxt = $(SRCtxt:.cpp=.o)
OBJsdl = $(SRCsdl:.cpp=.o)
OBJtest = $(SRCtest:.cpp=.o)

# noms des exécutables
BINtxt = bin/txt
BINsdl = bin/sdl
BINtest = bin/test_regression

# création des dossiers bin si inexistants
bin:
	mkdir -p bin

# compilation des exécutables
$(BINtxt): $(OBJtxt) | bin
	$(CC) $(OBJtxt) -o $(BINtxt)

$(BINsdl): $(OBJsdl) | bin
	$(CC) -o $(BINsdl) $(OBJsdl) $(LDFLAGSsdl)

$(BINtest): $(OBJtest) $(OBJtxt) | bin
	$(CC) $(OBJtest) $(OBJtxt) -o $(BINtest)

# compilation des fichiers cpp en fichiers objets
%.o: %.cpp
	$(CC) $(CFLAGStxt) -c $< -o $@

sdl/%.o: sdl/%.cpp
	$(CC) $(CFLAGSsdl) -c $< -o $@

sdl2/%.o: sdl2/%.cpp
	$(CC) $(CFLAGSsdl) -c $< -o $@

# compilation des tests de régression
$(BINtest): $(OBJtest) | bin
	$(CC) $(OBJtest) -o $(BINtest)

# nettoyage
clean:
	rm -f $(OBJtxt) $(OBJsdl) $(OBJtest) $(BINtxt) $(BINsdl) $(BINtest)

# exécution
run-txt: $(BINtxt)
	./$(BINtxt)

run-sdl: $(BINsdl)
	./$(BINsdl)


# règle principale
all: $(BINtxt) $(BINsdl) $(BINtest)







	

	






