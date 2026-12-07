# Creamos las macros para las subacrpetas que vamos a crear y las ya creadas
# src es donde están los código fuente (.cpp)
# include es donde está la estructuras de las clases (.h)
# obj es la subcarpeta donde guardamos los códigos objeto (.o)
# bin es la subcarpeta donde guardamos el ejecutable
SRC = src
INC = include
OBJ = obj
BIN = bin

# Cuando hago make se crean las subcarpetas con sus ficheros correspondientes y se genera el ejecutable
all: dirs $(BIN)/main

# make dirs: Crea las subcarpetas con sus ficheros correspondientes
dirs:
	mkdir -p $(OBJ) $(BIN)

# Genera el ejecutable donde sus dependecias son los ficheros objeto
$(BIN)/main: $(OBJ)/main.o $(OBJ)/Asignatura.o $(OBJ)/Estudiante.o $(OBJ)/Profesor.o $(OBJ)/SistemaMatriculas.o $(OBJ)/Fecha.o $(OBJ)/Tutoria.o
	g++ -o $(BIN)/main $(OBJ)/main.o $(OBJ)/Asignatura.o $(OBJ)/Estudiante.o $(OBJ)/Profesor.o $(OBJ)/SistemaMatriculas.o $(OBJ)/Fecha.o $(OBJ)/Tutoria.o

# Genera los ficheros objeto donde las dependencias están establecidas de la siguiente forma:
# accion: dependencias
$(OBJ)/main.o: $(SRC)/main.cpp $(INC)/Asignatura.h $(INC)/Estudiante.h $(INC)/Profesor.h $(INC)/SistemaMatriculas.h
	g++ -std=c++17 -Wall -Wextra -g -I$(INC) -c $(SRC)/main.cpp -o $(OBJ)/main.o

$(OBJ)/Asignatura.o: $(SRC)/Asignatura.cpp $(INC)/Asignatura.h
	g++ -std=c++17 -Wall -Wextra -g -I$(INC) -c $(SRC)/Asignatura.cpp -o $(OBJ)/Asignatura.o

$(OBJ)/Estudiante.o: $(SRC)/Estudiante.cpp $(INC)/Estudiante.h $(INC)/Asignatura.h
	g++ -std=c++17 -Wall -Wextra -g -I$(INC) -c $(SRC)/Estudiante.cpp -o $(OBJ)/Estudiante.o

$(OBJ)/Profesor.o: $(SRC)/Profesor.cpp $(INC)/Profesor.h $(INC)/Asignatura.h
	g++ -std=c++17 -Wall -Wextra -g -I$(INC) -c $(SRC)/Profesor.cpp -o $(OBJ)/Profesor.o

$(OBJ)/SistemaMatriculas.o: $(SRC)/SistemaMatriculas.cpp $(INC)/SistemaMatriculas.h $(INC)/Asignatura.h $(INC)/Estudiante.h $(INC)/Profesor.h
	g++ -std=c++17 -Wall -Wextra -g -I$(INC) -c $(SRC)/SistemaMatriculas.cpp -o $(OBJ)/SistemaMatriculas.o

$(OBJ)/Fecha.o: $(SRC)/Fecha.cpp $(INC)/Fecha.h
	g++ -std=c++17 -Wall -Wextra -g -I. -I$(INC) -c $(SRC)/Fecha.cpp -o $(OBJ)/Fecha.o

$(OBJ)/Tutoria.o: $(SRC)/Tutoria.cpp $(INC)/Tutoria.h $(INC)/Fecha.h
	g++ -std=c++17 -Wall -Wextra -g -I. -I$(INC) -c $(SRC)/Tutoria.cpp -o $(OBJ)/Tutoria.o
# make run ejecuta el ejecutable 
run: all
	./$(BIN)/main

# make clean borra los ficheros objeto y el ejecutable
clean:
	rm -f $(OBJ)/*.o $(BIN)/main

# Le dice a make que all, dirs, run y clean nos son ficheros , son acciones
.PHONY: all dirs run clean
