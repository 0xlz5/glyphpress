# Compiler and flags
CC = clang
CFLAGS = -Wall -Wextra -std=c99

# Object files
OBJS = main.o glyph.o huffman.o arithmetic.o bwt.o entropy_cache.o

# Target
TARGET = glyphpress

# Build
all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS) -lncurses -lm

# Clean
clean:
	rm -f *.o $(TARGET)
