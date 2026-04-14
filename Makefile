NAME= so_long
LIBFT_DIR = ./Libft
MLX_DIR= ./minilibx-linux

SRCS= srcs/main.c \
		srcs/parsing.c \
		srcs/utils.c \
		srcs/check_map.c \
		srcs/flood_fill.c \
		srcs/render.c \
		srcs/event.c

OBJS = $(SRCS:.c=.o)
CC = cc
CFLAGS= -Wall -Wextra -Werror -g3
MLXFLAGS = -L$(MLX_DIR) -lmlx -lXext -lX11 -lm
INCLUDES = -I ./includes -I $(LIBFT_DIR) -I $(MLX_DIR)

all: $(NAME)
$(NAME): $(OBJS)
	@make -C $(LIBFT_DIR)
	@make -C $(MLX_DIR)
	$(CC) $(CFLAGS) $(OBJS) -L$(LIBFT_DIR) -lft $(MLXFLAGS) -o $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	@make clean -C $(LIBFT_DIR)
	@make clean -C $(MLX_DIR)
	rm -f $(OBJS)

fclean: clean
	@make fclean -C $(LIBFT_DIR)
	rm -f $(NAME)
bonus: all
re: fclean all
.PHONY : all clean fclean re bonus
