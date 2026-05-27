# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: achoukei <achoukei@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/05/02 22:55:18 by achoukei          #+#    #+#              #
#    Updated: 2026/05/22 19:59:08 by achoukei         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = codexion
CC = cc
CFLAGS = -g -Wall -Wextra -Werror -pthread -std=c89 -I includes

SRC = main.c src/helpers/errors.c  src/init/init.c  src/scheduler/scheduler.c  src/simulation/coders_helper.c  src/simulation/monitor_helpers.c \
      src/helpers/helper_function.c  src/init/init_helpers.c  src/scheduler/scheduler_helper.c  src/simulation/coders_routine.c  src/simulation/simulation.c \
      src/helpers/time.c src/init/validation.c  src/simulation/coder_actions.c  src/simulation/monitor.c

OBJ = $(SRC:.c=.o)

RM = rm -f

VARS1 ?= 3    #number of coders
VARS2 ?= 450  #time to burnout
VARS3 ?= 100  #time to compile
VARS4 ?= 100  #time to debug
VARS5 ?= 100  #time to refactor
VARS6 ?= 2    #number of compiles required
VARS7 ?= 100  #dongle cooldown
VARS8 ?= edf  #scheduler

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(NAME)	

clean:
	$(RM) $(OBJ)

fclean: clean
	$(RM) $(NAME)

re: fclean all

run:
	./$(NAME) $(VARS1) $(VARS2) $(VARS3) $(VARS4) $(VARS5) $(VARS6) $(VARS7) $(VARS8) 

valgrind:
	valgrind --tool=helgrind ./$(NAME) $(VARS1) $(VARS2) $(VARS3) $(VARS4) $(VARS5) $(VARS6) $(VARS7) $(VARS8) 

debug:
	gdb -tui --args ./$(NAME) $(VARS1) $(VARS2) $(VARS3) $(VARS4) $(VARS5) $(VARS6) $(VARS7) $(VARS8) 

.PHONY: all clean fclean re run debug
