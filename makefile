# définir le compilateur
CC = g++

# options de compilation
CFLAGStxt = -std=c++11 -Wall -Iinclude -Isrc/txt -Iassets/external/rapidjson/include
CFLAGSsdl = -Wall -I/usr/include/SDL2 -D_REENTRANT -Iassets/external/rapidjson/include
LDFLAGSsdl = -lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer

# fichiers sources
SRCCore = $(wildcard src/core/*.cpp) 
SRCtxt = $(filter-out src/core/mainCore.cpp, $(SRCCore)) $(wildcard src/txt/*.cpp)
SRCsdl = $(filter-out src/core/mainCore.cpp, $(SRCCore)) $(wildcard src/sdl2/*.cpp)
SRCtest = $(filter-out src/sdl2/main_sdl.cpp, $(SRCsdl)) $(wildcard src/core/mainCore.cpp)

# fichiers objets
OBJtxt = $(SRCtxt:.cpp=.o)
OBJsdl = $(SRCsdl:.cpp=.o)
OBJtest = $(SRCtest:.cpp=.o)

# noms des exécutables
BINtxt = bin/txt
BINsdl = bin/sdl
BINtest = bin/test

# création des dossiers bin si inexistants
bin:
	mkdir -p bin

# compilation des exécutables
$(BINtxt): $(OBJtxt) | bin
	$(CC) $(OBJtxt) -o $(BINtxt)

$(BINsdl): $(OBJsdl) | bin
	$(CC) -o $(BINsdl) $(OBJsdl) $(LDFLAGSsdl)

$(BINtest): $(OBJtest) | bin
	$(CC) $(OBJtest) -o $(BINtest) $(LDFLAGSsdl)

# compilation des fichiers cpp en fichiers objets
# src/core/mainCore.o: src/core/mainCore.cpp
# 	$(CC) $(CFLAGStxt) -c $< -o $@

%.o: %.cpp
	$(CC) $(CFLAGStxt) -c $< -o $@

sdl2/%.o: sdl2/%.cpp
	$(CC) $(CFLAGSsdl) -c $< -o $@

docu:
	doxygen doc/Doxyfile

# nettoyage
clean:
	rm -f $(OBJtxt) $(OBJsdl) $(OBJtest) $(BINtxt) $(BINsdl) $(BINtest) 
	rm -rf doc/html/
	
# exécution
run-txt: $(BINtxt)
	./$(BINtxt)

run-sdl: $(BINsdl)
	./$(BINsdl)

run-test: $(BINtest)
	./$(BINtest)

# temporaire si run-val marche pr vous
valgrind : $(BINtest) 
	valgrind --leak-check=full --suppressions=suppress_gallium.supp ./$(BINtest)

run-val : $(BINtest)
	valgrind --leak-check=full ./$(BINtest)

# règle principale
all: $(BINtxt) $(BINsdl) $(BINtest)

