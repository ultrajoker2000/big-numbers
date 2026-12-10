bignum: bignum.o bigops.o bigmath.o menu.o main.o
	gcc -o bignum bignum.o bigops.o bigmath.o menu.o main.o

bignum.o: bignum.c bignum.h
	gcc -Wall -Wextra -std=c11 -c bignum.c -o bignum.o

bigops.o: bigops.c bigops.h bignum.h
	gcc -Wall -Wextra -std=c11 -c bigops.c -o bigops.o

bigmath.o: bigmath.c bigmath.h bigops.h bignum.h
	gcc -Wall -Wextra -std=c11 -c bigmath.c -o bigmath.o

menu.o: menu.c menu.h bigmath.h bigops.h bignum.h
	gcc -Wall -Wextra -std=c11 -c menu.c -o menu.o

main.o: main.c menu.h
	gcc -Wall -Wextra -std=c11 -c main.c -o main.o

clean:
	rm -f *.o bignum out.txt