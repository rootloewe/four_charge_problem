CC := g++
BIN_DIR := build
OBJ_DIR := build
SRC_FILES := $(wildcard *.cpp)
OBJ_FILES := $(patsubst %.cpp, $(OBJ_DIR)/%.o, $(SRC_FILES))
CFLAGS := -W -Wall -O3
NAME := serial

all: $(NAME)

$(NAME): $(OBJ_FILES)
	$(CC) $(CFLAGS) -o $(BIN_DIR)/$(NAME) $^

$(OBJ_DIR)/%.o: %.cpp
	$(CC) $(CFLAGS) -c -o $@ $<

install:
	install --mode=777 $(NAME) $(BIN_DIR)/

clean:
	rm $(OBJ_DIR)/*.o $(BIN_DIR)/$(NAME)

uninstall:
	rm $(BIN_DIR)/$(NAME)

.PHONY: all clean

