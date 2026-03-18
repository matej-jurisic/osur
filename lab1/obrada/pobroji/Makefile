debug ?= 1
CFLAGS= -MMD -DDEBUG=$(debug)

NAME = pobroji

$(NAME).o: $(NAME).c
	gcc $(CFLAGS) -c $< -o $@

brisi obrisi:
	rm -f $(NAME).o $(NAME).d

-include $(NAME).d