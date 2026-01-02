
SRC = main.c file.c populate.c contact.c
OBJ = $(patsubst %.c, %.o, $(SRC))

qwert.exe: $(OBJ)
	gcc -o qwert.exe $(OBJ)

%.o: %.c
	gcc -c $< -o $@

clean:
	rm -f *.o *.exe
	



