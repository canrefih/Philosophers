BONUS_NAME   = philo_bonus

SRC_BONUS    = main_bonus.c \
               init_bonus.c \
               utils_bonus.c \
               simulation_bonus.c \
               monitor_bonus.c
OBJS_BONUS   = $(SRC_BONUS:.c=.o)

HEADER       = philo_bonus.h

CC           = cc
CFLAGS       = -Wall -Wextra -Werror -pthread
RM           = rm -f

GREEN        = \033[0;32m
YELLOW       = \033[0;33m
RESET        = \033[0m

# 1. DÜZELTME: all kuralı eklendi, varsayılan olarak bonusu derler
all: $(BONUS_NAME)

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

# 2. DÜZELTME: $(OBJS) kaldırıldı, sadece bonusa ait objeler temizlenir
clean:
	@$(RM) $(OBJS_BONUS)
	@echo "$(YELLOW)Object files cleaned.$(RESET)"

# 2. DÜZELTME: $(NAME) kaldırıldı, sadece bonusa ait binary temizlenir
fclean: clean
	@$(RM) $(BONUS_NAME)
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

# Valgrind esnek testi.
ARGS ?= 1 800 200 200
val_bonus: $(BONUS_NAME)
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes --trace-children=yes ./$(BONUS_NAME) $(ARGS)

# 3. DÜZELTME: .PHONY listesi güncellendi (val kaldırıldı, val_bonus doğrulandı)
.PHONY: all clean fclean re bonus thread sanitize val_bonus