TARGET = execute
CC=gcc
LDFLAGS=-lSDL2 -lSDL2_image -fsanitize=address
CFLAGS= -std=gnu11 -Wall -pedantic -O3 -g -fsanitize=address
SRCS = main.c fonction_annexe.c
OBJS = $(SRCS:.c=.o) 

all : $(TARGET)
	./$(TARGET)

$(TARGET): $(OBJS)
	$(CC) $^ $(LDFLAGS) -o $@
	


%.o: %.c 
	$(CC) $(CFLAGS) -c $< -o $@

clean : 
	rm -f $(OBJS) $(TARGET)

reload :
	make clean
	make all
