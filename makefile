exec.out: main.o create_dabs.o search.o invert.o display.o save.o update.o
	gcc -o exec.out main.o create_dabs.o search.o invert.o display.o save.o update.o
main.o:main.c
	gcc -c main.c

create_dabs.o:create_dabs.c
	gcc -c create_dabs.c
search.o:search.c
	gcc -c search.c
invert.o:invert.c
	gcc -c invert.c
display.o:display.c
	gcc -c display.c
save.o:save.c
	gcc -c save.c
update.o:update.c
	gcc -c update.c
clean:
	rm *.exe *.o

