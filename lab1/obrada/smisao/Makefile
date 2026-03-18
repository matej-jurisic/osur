debug ?= 1
CFLAGS = -MMD -D DEBUG=$(debug)

NAME = smisao

PODDIRS = dublje na-brzinu

$(NAME)-obj.o: $(NAME).o dublje/dublje.o na-brzinu/na-brzinu.o
	ld -r $^ -o $@

$(NAME).o: $(NAME).c
	gcc $(CFLAGS) -c $< -o $@

dublje/dublje.o:
	$(MAKE) -C dublje debug=$(debug)

na-brzinu/na-brzinu.o:
	$(MAKE) -C na-brzinu debug=$(debug)

brisi obrisi:
	rm -f $(NAME).o $(NAME).d $(NAME)-obj.o
	for d in $(PODDIRS); do $(MAKE) -C $$d brisi; done

-include $(NAME).d
