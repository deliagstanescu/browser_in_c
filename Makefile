v1 = gcc
v2 = -Wall -Wextra
problem = tema1
sources = tema1.c functions.c
objects = $(sources:.c=.o)

all: $(problem)

$(problem): $(objects)
	$(v1) $(objects) -o $(problem)

%.o: %.c
	$(v1) $(v2) -c $< -o $@

run: all
	./$(problem)

clean:
	rm -f $(problem) *.o