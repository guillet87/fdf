NAME = fdf

SRC =	fdf.c \
		reading.c \
		drawing.c \
		color.c \
		errors.c \
		utils_1.c \
		utils_2.c \
		utils_3.c \
		./gnl/get_next_line.c \
		./gnl/get_next_line_utils.c

MLX = ./minilibx-linux/libmlx.a

LIB = ./libft/libft.a

GNL = ./gnl/get_next_line

CFLAGS = -Wall -Wextra -Werror
CC = gcc
RM = rm -f

OBJ = $(SRC:.c=.o)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@ 

$(NAME): $(MLX) $(LIB) $(OBJ)
	$(CC) $(CFLAGS) -o $(NAME) $(OBJ) $(LIB) $(MLX) -L ./minilibx-linux -lmlx -lXext -lX11

$(MLX):
	make -C ./minilibx-linux all

$(LIB):
	make -C ./libft all

all : $(NAME)

clean :
	$(RM) $(OBJ)
	make -C ./minilibx-linux/ clean
	make -C ./libft/ clean

fclean: clean
	$(RM) $(NAME)
	make -C ./libft/ fclean

re: fclean all