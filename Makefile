TARGET = execute
CC=gcc
LDFLAGS=-lSDL2 -lSDL2_image
CFLAGS= -std=gnu11 -Wall -pedantic -O3
SRCS = main.c fonction_annexe.c
OBJS = $(SRCS:.c=.o) 

all : $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $^ $(LDFLAGS) -o $@
	./$@


%.o: %.c 
	$(CC) $(CFLAGS) -c $< -o $@

clean : 
	rm -f $(OBJS) $(TARGET)