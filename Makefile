CC = gcc
CFLAGS = -g3 -DEVAL -std=gnu11 -Wall -Werror -O2 
LD = lm -fsanitize=address

TARGET = lww
SRCS = src/main.c src/help.c src/safe_close/safe_close.c 
OBJS = $(patsubst src/%.c,build/%.o,$(SRCS))

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET) $(LDFLAGS)

build/%.o: src/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf build $(TARGET)

.PHONY: all clean