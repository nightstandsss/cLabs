app: main.o data.o module1.o module2.o module3.o module4.o
	gcc -o app main.o data.o module1.o module2.o module3.o module4.o

data.o: data.c common.h
	gcc -c data.c -o data.o

module1.o: module1.c common.h module1.h
	gcc -c module1.c -o module1.o

module2.o: module2.c common.h module2.h
	gcc -c module2.c -o module2.o

module3.o: module3.c common.h module3.h
	gcc -c module3.c -o module3.o

module4.o: module4.c common.h module1.h module2.h module3.h module4.h
	gcc -c module4.c -o module4.o

main.o: main.c common.h module1.h module2.h module4.h
	gcc -c main.c -o main.o

clean:
	rm -f *.o app