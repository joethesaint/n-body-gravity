CC=gcc
CFLAGS=-Wall -I/usr/include/SDL2 -O2
LDFLAGS=-lSDL2 -lm

EXE=nbody_sim

SRCS=main.c body.c
OBJS=$(SRCS:.c=.o)

all: $(EXE)

$(EXE): $(OBJS)
	$(CC) $(OBJS) -o $(EXE) $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(EXE)
