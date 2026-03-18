debug ?= 1
CFLAGS= -MMD -DDEBUG=$(debug)

NAME = tipkovnica

$(NAME).o: $(NAME).c
	gcc $(CFLAGS) -c $< -o $@

brisi obrisi:
	rm -f $(NAME).o $(NAME).d

-include $(NAME).d