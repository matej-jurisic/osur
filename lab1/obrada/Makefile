debug ?= 1
CFLAGS = -MMD -D DEBUG=$(debug)

NAME = obrada

PODDIRS = pobroji smisao

$(NAME)-obj.o: $(NAME).o pobroji/pobroji.o smisao/smisao-obj.o
	ld -r $^ -o $@

$(NAME).o: $(NAME).c
	gcc $(CFLAGS) -c $< -o $@

pobroji/pobroji.o:
	$(MAKE) -C pobroji debug=$(debug)

smisao/smisao-obj.o:
	$(MAKE) -C smisao debug=$(debug)

brisi obrisi:
	rm -f $(NAME).o $(NAME).d $(NAME)-obj.o
	for d in $(PODDIRS); do $(MAKE) -C $$d brisi; done

-include $(NAME).d
