CFLAGS= -Wall -pedantic 
LDFLAGS= 

.PHONY = simul calc show run clean mrproper

simul.o: simul.c 
	gcc $(CFLAGS) -c simul.c

simul: simul.o
	gcc $(LDFLAGS) -o simul simul.o -lm 

calc: simul 
	./simul

show: data.txt 
	python3 grapher.py 

run: calc show

clean: 
	rm -f *.o core 

mrproper: clean
	rm -f simul
	rm -f data.txt



