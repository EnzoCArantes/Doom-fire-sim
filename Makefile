CC=g++
CFLAGS=-std=c++11 -Wall
SRC_DIR=src
INCLUDE_DIR=include
OBJ_DIR=obj
BIN_DIR=bin

all: doom_fire.out
	mkdir -p bin include obj src

$(OBJ_DIR)/fire_manager.o: $(INCLUDE_DIR)/fire_manager.hpp $(SRC_DIR)/fire_manager.cpp
	$(CC) $(CFLAGS) -c $(SRC_DIR)/fire_manager.cpp -I$(INCLUDE_DIR) -o $(OBJ_DIR)/fire_manager.o

$(OBJ_DIR)/main.o: $(INCLUDE_DIR)/fire_manager.hpp $(SRC_DIR)/main.cpp $(SRC_DIR)/fire_manager.cpp
	$(CC) $(CFLAGS) -c $(SRC_DIR)/main.cpp -I$(INCLUDE_DIR) -o $(OBJ_DIR)/main.o

doom_fire.out: $(OBJ_DIR)/fire_manager.o $(OBJ_DIR)/main.o
	$(CC) $(CFLAGS) $(OBJ_DIR)/fire_manager.o $(OBJ_DIR)/main.o `pkg-config --cflags sdl3` `pkg-config --libs sdl3` -o $(BIN_DIR)/doom_fire.out

clean:
	rm -f $(BIN_DIR)/doom_fire.out $(OBJ_DIR)/*.o

run: doom_fire.out
	./$(BIN_DIR)/doom_fire.out