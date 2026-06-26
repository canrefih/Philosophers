NAME        = philo
BONUS_NAME  = philo_bonus

SRC         = 	main.c \
				init.c \
				utils.c \
				utils_cn.c \
				simulation.c \
				simulation_cn.c
OBJS        = $(SRC:.c=.o)

SRC_BONUS   = main_bonus.c
OBJS_BONUS  = $(SRC_BONUS:.c=.o)

HEADER      = philo.h

CC          = cc
CFLAGS      = -Wall -Wextra -Werror -pthread
RM          = rm -f

GREEN       = \033[0;32m
YELLOW      = \033[0;33m
RESET       = \033[0m

# -------------------------------------------------------------------
# NORMAL PHILOSOPHERS
all: $(NAME)

$(NAME): $(OBJS)
	@echo "$(YELLOW)Compiling normal philo...$(RESET)"
	@$(CC) $(CFLAGS) $(OBJS) -o $(NAME)
	@echo "$(GREEN)Successfully created: $(NAME)$(RESET)"

# -------------------------------------------------------------------
# BONUS PHILOSOPHERS
bonus: $(BONUS_NAME)

$(BONUS_NAME): $(OBJS_BONUS)
	@echo "$(YELLOW)Compiling bonus philo...$(RESET)"
	@$(CC) $(CFLAGS) $(OBJS_BONUS) -o $(BONUS_NAME)
	@echo "$(GREEN)Successfully created: $(BONUS_NAME)$(RESET)"

# -------------------------------------------------------------------

%.o: %.c $(HEADER)
	@$(CC) $(CFLAGS) -c $< -o $@

clean:
	@$(RM) $(OBJS) $(OBJS_BONUS)
	@echo "$(YELLOW)Object files cleaned.$(RESET)"

fclean: clean
	@$(RM) $(NAME) $(BONUS_NAME)
	@echo "$(YELLOW)Program cleaned.$(RESET)"

re: fclean all

# CFLAGS değişkenini -fsanitize=thread ile günceller ve her şeyi baştan derler
thread: fclean
	@echo "$(YELLOW)Compiling all files with ThreadSanitizer...$(RESET)"
	@$(MAKE) all CFLAGS="$(CFLAGS) -fsanitize=thread -g"
	@echo "$(GREEN)Compiled with ThreadSanitizer. Run your tests now!$(RESET)"

# CFLAGS değişkenini -fsanitize=address ile günceller ve her şeyi baştan derler
sanitize: fclean
	@echo "$(YELLOW)Compiling all files with AddressSanitizer...$(RESET)"
	@$(MAKE) all CFLAGS="$(CFLAGS) -fsanitize=address -g"
	@echo "$(GREEN)Compiled with AddressSanitizer.$(RESET)"

# Valgrind esnek testi. Terminalden 'make val ARGS="5 800 200 200"' şeklinde de beslenebilir.
# Eğer ARGS boş bırakılırsa varsayılan olarak eski testini (1 800 200 200) çalıştırır.
ARGS ?= 1 800 200 200
val: $(NAME)
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./philo $(ARGS)
val_bonus: $(BONUS_NAME)
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./$(BONUS_NAME) $(ARGS)

.PHONY: all clean fclean re bonus thread sanitize val val_bonus