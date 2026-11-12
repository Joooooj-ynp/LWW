CC = gcc
CFLAGS = -g3 -DEVAL -std=gnu11 -O0 -fsanitize=address -D DEBUG 
LDFLAGS = -lm -lncurses

TARGET = lww
SRCS = src/main.c src/help.c src/setting.c src/read_mode.c src/safe_close/safe_close.c  src/safe_close/garbage.c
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