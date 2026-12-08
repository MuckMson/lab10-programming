CC      ?= cc
CFLAGS  ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
CPPFLAGS ?=
LDFLAGS ?=

TARGET = wordle
SRC    = main.c draw.c generator.c proverka.c scores.c
OBJ    = $(SRC:.c=.o)
DEPS   = $(OBJ:.o=.d)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(LDFLAGS) -o $@ $(OBJ)

%.o: %.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

run: $(TARGET)
	./$(TARGET)

rebuild: clean all

clean:
	rm -f $(TARGET) $(OBJ) $(DEPS)

-include $(DEPS)

.PHONY: all run rebuild clean
