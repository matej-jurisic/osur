debug ?= 1
CFLAGS = -MMD -D DEBUG=$(debug)

NAME = izlaz

PODDIRS = datoteka ispis

$(NAME)-obj.o: $(NAME).o datoteka/datoteka.o ispis/ispis.o
	ld -r $^ -o $@

$(NAME).o: $(NAME).c
	gcc $(CFLAGS) -c $< -o $@

datoteka/datoteka.o:
	$(MAKE) -C datoteka debug=$(debug)

ispis/ispis.o:
	$(MAKE) -C ispis debug=$(debug)

brisi obrisi:
	rm -f $(NAME).o $(NAME).d $(NAME)-obj.o
	for d in $(PODDIRS); do $(MAKE) -C $$d brisi; done

-include $(NAME).d
