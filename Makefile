OBJ := $(patsubst %.c, %.o, $(wildcard *.c))

address.exe: $(OBJ)
	gcc -o $@ $^

clean:
	rm -f *.exe *.o
