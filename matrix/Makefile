NAME = main
SRC = src
OBJ = obj
BIN = bin
TEST = test

CC = gcc
CFLAGS = -g -Wall -Wextra -Wno-missing-braces -O3 -I$(SRC)
LDFLAGS = -lm
LDLIBS =

EXEC = $(BIN)/$(NAME)

BIN_SRCS = $(wildcard $(SRC)/*.c)
LIB_SRCS = $(wildcard $(SRC)/*/*.c)
ALL_SRCS = $(BIN_SRCS) $(LIB_SRCS)

LIB_OBJS = $(patsubst $(SRC)/%.c, $(OBJ)/%.o, $(LIB_SRCS))
BIN_OBJS = $(patsubst $(SRC)/%.c, $(OBJ)/%.o, $(BIN_SRCS))
BINS = $(patsubst $(SRC)/%.c, $(BIN)/%, $(BIN_SRCS))
DEPS = $(patsubst $(SRC)/%.c, $(OBJ)/%.d, $(ALL_SRCS))

TEST_SRCS = $(wildcard $(TEST)/*.c)
TEST_BINS = $(patsubst $(TEST)/%.c, $(BIN)/$(TEST)/%, $(TEST_SRCS))

all: $(BINS)

$(BIN)/%: $(OBJ)/%.o $(LIB_OBJS)
	@mkdir -p $(@D)
	$(CC) $(LDFLAGS) $(LDLIBS) $^ -o $@

$(OBJ)/%.o: $(SRC)/%.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) $< -c -MMD -o $@

run: $(EXEC)
	@$(EXEC)

test: $(TEST_BINS)
	@$(TEST)/run_tests.sh $^

$(BIN)/$(TEST)/%: $(TEST)/%.c $(LIB_OBJS)
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) $(LDFLAGS) $< $(LIB_OBJS) -MMD -o $@

watch:
	@find $(SRC) -type f | entr -c make run -B

clean:
	@rm -rf $(BIN) $(OBJ)

-include $(DEPS)

debug:
	@echo LIB_SRCS = $(LIB_SRCS)
	@echo LIB_OBJS = $(LIB_OBJS)
	@echo DEPS = $(DEPS)
	@echo ALL_SRCS = $(ALL_SRCS)
	@echo BINS = $(BINS)
	@echo TEST_SRCS = $(TEST_SRCS)
	@echo TEST_BINS = $(TEST_BINS)

.PHONY: all run watch clean debug test
.SECONDARY: $(LIB_OBJS) $(BIN_OBJS)
