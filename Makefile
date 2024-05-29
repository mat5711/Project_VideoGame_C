TARGET = execute
CC=gcc
LDFLAGS=-lSDL2 -lSDL2_image -lSDL2_mixer
CFLAGS= -std=gnu11 -Wall -pedantic -O3 -g -fsanitize=address
SRCS = main.c fonction_annexe.c fonctions_deplacements.c compteur_piece.c
SRCS_TEST = test.c fonction_annexe.c fonctions_deplacements.c compteur_piece.c
OBJS = $(SRCS:.c=.o)
OBJS_TEST = $(SRCS_TEST:.c=.o)

all : $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $^ $(LDFLAGS) $(CFLAGS) -o $(TARGET)
	./$(TARGET)
	
try: $(OBJS)
	$(CC) $^ $(LDFLAGS) $(CFLAGS) -o $(TARGET)

test: $(OBJS_TEST)
	$(CC) $^ $(LDFLAGS) $(CFLAGS) -o test
	./test

%.o: %.c 
	$(CC) $(CFLAGS) -c $< -o $@

clean : 
	rm -f $(OBJS) $(TARGET) $(OBJS_TEST) test

reload :
	make clean
	make all
