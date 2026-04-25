CC=gcc

OBJ = main.o temp.o motor.o

acc: $(OBJ)
	$(CC) -o acc $(OBJ)

%.o: %.c
	$(CC) -c $<

clean:
	rm -f *.o acc
