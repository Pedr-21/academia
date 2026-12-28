CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -Iinclude

TARGET = academia
SRCS = src/main.c src/aluno.c src/arquivo.c src/validacao.c
OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)
