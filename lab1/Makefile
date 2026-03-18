debug ?= 1 #isključiti dodavanjem debug=0 pri make-u, npr. $ make debug=0 run

CFLAGS = -MMD -D DEBUG=$(debug)
LDFLAGS = -O3
LDLIBS =

PODDIRS = ulaz obrada izlaz

PROG = prog

$(PROG): main.o $(PODOBJ) ulaz/ulaz-obj.o obrada/obrada-obj.o izlaz/izlaz-obj.o
	gcc $(LDFLAGS) $^ $(LDLIBS) -o $(PROG)

main.o: main.c
	gcc $(CFLAGS) -c $< -o $@

ulaz/ulaz-obj.o:
	$(MAKE) -C ulaz debug=$(debug)

obrada/obrada-obj.o:
	$(MAKE) -C obrada debug=$(debug)

izlaz/izlaz-obj.o:
	$(MAKE) -C izlaz debug=$(debug)

run: $(PROG)
	./$(PROG)

brisi obrisi:
	rm -f main.o main.d $(PROG)
	for d in $(PODDIRS); do $(MAKE) -C $$d brisi; done

-include main.d
