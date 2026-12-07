confronto_tra_stringhe: confronto_tra_stringhe.c Makefile
	gcc -ansi -Wall -O confronto_tra_stringhe.c -o confronto_tra_stringhe

pulisci:
	rm -f confronto_tra_stringhe.o

pulisci_tutto:
	rm -f confronto_tra_stringhe confronto_tra_stringhe.o
