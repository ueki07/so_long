CC = cc

CFLAGS = -Wall -Wextra -Werror -g

LIBSUPP = -lm minilibx-linux/libmlx.a

INCLUDE = -Iminilibx -Ilibft -Iincludes

SRCS = sources/main.c \
     sources/handle_map.c \
     sources/utils.c \
     sources/get_next_line.c \
     sources/utils2.c \
     sources/checking.c \
     sources/checking2.c \
     sources/check_path.c \
     sources/handle_mlx.c \
     sources/move.c \
     sources/utils3.c

MLX_GIT = https://github.com/42paris/minilibx-linux.git
MLXDIR = minilibx-linux
MLX = $(MLXDIR)/libmlx.a

OBJDIR = build
OBJS = $(SRCS:%.c=$(OBJDIR)/%.o)

NAME = so_long

RED = \033[1;31m
GREEN = \033[1;32m
YELLOW = \033[1;33m
DEFAULT = \033[0m

all: $(MLX) $(NAME)

$(MLX):
	@if [ ! -d "$(MLXDIR)" ]; then \
		echo "$(YELLOW)Cloning MiniLibX...$(DEFAULT)" ; \
		git clone $(MLX_GIT) $(MLXDIR) ; \
	else \
		echo "$(GREEN)MiniLibX directory already exists.$(DEFAULT)" ; \
	fi
	@echo "$(YELLOW)Compiling MiniLibX...$(DEFAULT)"
	@$(MAKE) -C $(MLXDIR)
	@echo "$(GREEN)MiniLibX compiled!$(DEFAULT)"

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME) $(LIBSUPP) -lXext -lX11 -lm

$(OBJDIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDE) -c $< -o $@

clean:
	rm -rf $(OBJDIR)
	@if [ -d "$(MLXDIR)" ]; then $(MAKE) -C $(MLXDIR) clean; fi
	@echo "$(YELLOW)object files deleted.$(DEFAULT)"

fclean: clean
	$(RM) $(NAME)
	$(RM) -r $(MLXDIR)
	@echo "$(RED)all files deleted.$(DEFAULT)"

re: fclean all

.PHONY: all clean fclean re

