# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: nkerstin <nkerstin@student.42heilbronn.    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/09/11 18:14:47 by nkerstin          #+#    #+#              #
#    Updated: 2026/11/13 22:57:00 by nkerstin         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

CC = cc
CFLAGS = -Wall -Wextra -Werror -pthread

NAME = codexion

SRC_DIR = coders
OBJ_DIR = obj

SRCS =  coders/parser.c			\
		coders/main.c			\
		coders/logger.c			\
		coders/simulation.c		\
		coders/time.c			\
		coders/heap.c			\
		coders/heap_utils.c		\
		coders/coder_utils.c	\
		coders/dongle_utils.c	\
		coders/coder.c			\
		coders/monitor.c		\
		coders/dongle.c


OBJS = $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SRCS))

GREEN      = \033[0;32m
RED        = \033[0;31m
YELLOW     = \033[0;33m
RESET      = \033[0m

define BAR
printf "$(1)$(2)$(RESET)\n"; printf "$(1)["; \
for i in $$(seq 1 20); do printf "■"; sleep 0.02; done; \
printf "] 100%%$(RESET)\n"
endef

all: $(NAME)

$(NAME): $(OBJS)
	@$(call BAR,$(GREEN),Compiling codexion...)
	@$(CC) $(CFLAGS) -o $@ $^

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	@$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR):
	@mkdir -p $(OBJ_DIR)

clean:
	@$(call BAR,$(RED),Deleting...)
	@rm -rf $(OBJ_DIR)

fclean: clean
	@rm -f $(NAME)
	@rm -rf $(OBJ_DIR)

re: fclean all

.PHONY: all re clean fclean