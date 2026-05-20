PROJDIR := $(CURDIR)
OBJDIR := $(PROJDIR)/obj
SOURCEDIR := $(PROJDIR)/Sources

NAME = philo

SOURCESDIRS = $(SOURCEDIR)

SRCS := 	Sources/main.c		\
		Sources/init_program.c	\
		Sources/init_utils.c	\
		Sources/thread_utils.c	\
		Sources/monitoring.c	\
		Sources/routine.c		\
		Sources/utils.c

OBJS := $(SRCS:.c=.o)

CC := cc

CFLAGS := -Wall -Werror -Wextra

all: $(NAME)

$(OBJDIR)/%.o: $(SOURCEDIR)/%.c
	mkdir -p $(OBJDIR)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(NAME): $(addprefix $(OBJDIR)/, $(notdir $(OBJS)))
	$(CC) $(CFLAGS) -o $@ $^

clean:
	rm -rf $(OBJDIR)
	@echo "Object files cleaned."

fclean: clean
	rm -f $(NAME)
	@echo "Fully Cleaned."

re: fclean all

.PHONY: re clean fclean all
