all: app

app: main.o horse_file.o menu.o
	gcc -o app main.o horse_file.o menu.o

main.o: main.c horse_file.h
	gcc -c main.c

horse_file.o: horse_file.c horse_file.h
	gcc -c horse_file.c

menu.o: menu.c horse_file.h
	gcc -c menu.c

run: app
	./app

clean:
	rm -f main.o horse_file.o menu.o app
