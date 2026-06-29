CFLAGS = -O3 `sdl2-config --cflags`
LDFLAGS = `sdl2-config --libs` -lSDL2_ttf -lm

INC = sdl2-light.h monde.h textures.h
SRC = main.c sdl2-light.c monde.c textures.c 
OBJ = $(SRC:%.c=%.o)

INC2 = monde.h 
SRC2 = monde.c tests.c
OBJ2 = $(SRC2:%.c=%.o)

PROG = spacecorridor

%.o: %.c $(INC)
	gcc $(CFLAGS) -c $<

spacecorridor: $(OBJ)
	gcc $(CFLAGS) $(OBJ) $(LDFLAGS) -o $@

tests: $(OBJ2)
	gcc $(CFLAGS) $(OBJ2) $(LDFLAGS) -o $@

doc: $(PROG)
	doxygen ./$(PROG)
	make -C latex

clean:
	rm -f *~ *.o $(PROG)
	rm -rf latex html

