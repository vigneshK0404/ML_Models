CC = g++
CFLAGS = -std=c++17 -g -fPIC
INCLUDE_DIR = .
LIB_NAME = libdata.so

OBJ_DIR = obj
LIB_DIR = lib

OBJ = $(OBJ_DIR)/data.o $(OBJ_DIR)/dataHandler.o

all: $(LIB_DIR)/$(LIB_NAME)

# Build shared library
$(LIB_DIR)/$(LIB_NAME): $(OBJ_DIR) $(LIB_DIR) $(OBJ)
	$(CC) -shared -o $@ $(OBJ)

# Compile object files
$(OBJ_DIR)/data.o: data.cxx data.hpp
	$(CC) $(CFLAGS) -I$(INCLUDE_DIR) -c $< -o $@

$(OBJ_DIR)/dataHandler.o: dataHandler.cxx dataHandler.hpp data.hpp
	$(CC) $(CFLAGS) -I$(INCLUDE_DIR) -c $< -o $@

# Create directories if missing
$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

$(LIB_DIR):
	mkdir -p $(LIB_DIR)

clean:
	rm -rf $(OBJ_DIR) $(LIB_DIR)

