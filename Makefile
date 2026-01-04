# Makefile for Windows Antivirus Scanner (Cross-Compilation)

# Define the compiler
CC = x86_64-w64-mingw32-gcc
WINDRES = x86_64-w64-mingw32-windres

# Compiler flags
CFLAGS = -Wall -Wextra -std=c99 -g

# Linker flags
LDFLAGS = -lcomctl32 -lgdi32 -lshlwapi -lole32

# Source files
SRC_DIR = src
SOURCES = $(SRC_DIR)/main.c
RESOURCES = $(SRC_DIR)/resources.rc

# Object files
OBJ_DIR = obj
OBJECTS = $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SOURCES))
RES_OBJ = $(OBJ_DIR)/resources.o

# Target executable
TARGET = antivirus.exe

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJECTS) $(RES_OBJ)
	$(CC) $(OBJECTS) $(RES_OBJ) -o $(TARGET) $(LDFLAGS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/resources.o: $(RESOURCES) | $(OBJ_DIR)
	$(WINDRES) $< -O coff -o $@

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

clean:
	rm -rf $(OBJ_DIR) $(TARGET)
