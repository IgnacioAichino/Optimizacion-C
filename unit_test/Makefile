all: lab3_opt lab3 

lab3_opt: laboratorio3_opt.o
	gcc -o lab3_opt laboratorio3_opt.o

lab3: laboratorio3.o
	gcc -o lab3 laboratorio3.o

laboratorio3.o: laboratorio3.c
	gcc -c laboratorio3.c 	

laboratorio3_opt.o: laboratorio3_opt.c
	gcc -c laboratorio3_opt.c 
	

clean: 
		rm -f *o lab3  lab3_opt log.txt log_opt.txt