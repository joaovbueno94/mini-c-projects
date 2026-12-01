CC = gcc
CFLAGS = -g -Wall -Wextra -Wno-missing-braces
LDFLAGS =
LDLIBS =

NAME = main
SRC = src
OBJ = obj
BIN = bin

EXEC = $(BIN)/$(NAME)

BIN_SRCS = $(wildcard $(SRC)/*.c)
LIB_SRCS = $(wildcard $(SRC)/*/*.c)
ALL_SRCS = $(BIN_SRCS) $(LIB_SRCS)

LIB_OBJS = $(patsubst $(SRC)/%.c, $(OBJ)/%.o, $(LIB_SRCS))
BINS = $(patsubst $(SRC)/%.c, $(BIN)/%, $(BIN_SRCS))
DEPS = $(patsubst $(SRC)/%.c, $(OBJ)/%.d, $(ALL_SRCS))

all: $(BINS)

$(BIN)/%: $(OBJ)/main.o $(LIB_OBJS)
	@mkdir -p $(@D)
	$(CC) $(LDFLAGS) $(LDLIBS) $^ -o $@

$(OBJ)/%.o: $(SRC)/%.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) $< -c -MMD -o $@

run: $(EXEC)
	@$(EXEC)


watch:
	@find $(SRC) -type f | entr -c make run

clean:
	@rm -rf $(BIN) $(OBJ)

-include $(DEPS)

debug:
	@echo LIB_SRCS = $(LIB_SRCS)
	@echo LIB_OBJS = $(LIB_OBJS)
	@echo DEPS = $(DEPS)
	@echo ALL_SRCS = $(ALL_SRCS)
	@echo BINS = $(BINS)

.PHONY: all run watch clean debug
