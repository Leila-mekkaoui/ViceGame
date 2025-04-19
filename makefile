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

# fichiers objets (dans le dossier obj)
OBJtxt = $(addprefix obj/,$(notdir $(SRCtxt:.cpp=.o)))
OBJsdl = $(addprefix obj/,$(notdir $(SRCsdl:.cpp=.o)))
OBJtest = $(addprefix obj/,$(notdir $(SRCtest:.cpp=.o)))

# noms des exécutables
BINtxt = bin/txt
BINsdl = bin/sdl
BINtest = bin/test

# création des dossiers bin et obj si inexistants
bin:
	mkdir -p bin

obj:
	mkdir -p obj

# compilation des exécutables
$(BINtxt): $(OBJtxt) | bin
	$(CC) $(OBJtxt) -o $(BINtxt)

$(BINsdl): $(OBJsdl) | bin
	$(CC) -o $(BINsdl) $(OBJsdl) $(LDFLAGSsdl)

$(BINtest): $(OBJtest) | bin
	$(CC) $(OBJtest) -o $(BINtest) $(LDFLAGSsdl)

# compilation des fichiers cpp en fichiers objets dans obj/
obj/%.o: src/core/%.cpp | obj
	$(CC) $(CFLAGStxt) -c $< -o $@

obj/%.o: src/txt/%.cpp | obj
	$(CC) $(CFLAGStxt) -c $< -o $@

obj/%.o: src/sdl2/%.cpp | obj
	$(CC) $(CFLAGSsdl) -c $< -o $@

docu:
	doxygen doc/Doxyfile

# nettoyage
clean:
	rm -f $(OBJtxt) $(OBJsdl) $(OBJtest) $(BINtxt) $(BINsdl) $(BINtest) 
	rm -rf doc/html/
	rm -f obj/*.o

clean-win:
	del /Q obj\*.o
	del /Q bin\*.exe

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

