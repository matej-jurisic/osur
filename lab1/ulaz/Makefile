debug ?= 1
CFLAGS = -MMD -D DEBUG=$(debug)

NAME = ulaz

PODDIRS = datoteka generator tipkovnica

$(NAME)-obj.o: $(NAME).o datoteka/datoteka.o generator/generator.o tipkovnica/tipkovnica.o
	ld -r $^ -o $@

$(NAME).o: $(NAME).c
	gcc $(CFLAGS) -c $< -o $@

datoteka/datoteka.o:
	$(MAKE) -C datoteka debug=$(debug)

generator/generator.o:
	$(MAKE) -C generator debug=$(debug)

tipkovnica/tipkovnica.o:
	$(MAKE) -C tipkovnica debug=$(debug)

brisi obrisi:
	rm -f $(NAME).o $(NAME).d $(NAME)-obj.o
	for d in $(PODDIRS); do $(MAKE) -C $$d brisi; done

-include $(NAME).d
