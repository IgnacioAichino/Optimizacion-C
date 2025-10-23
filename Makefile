CFLAGS = -Wall -pedantic -Werror -Wextra  -std=gnu11 -O0 -pg

lab3_opt: laboratorio3.c
	gcc $(CFLAGS) laboratorio3.c -o lab3
	time ./lab3
	

clean: 
		rm -f *o lab3 log.txt