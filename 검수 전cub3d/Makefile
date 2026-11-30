# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: jeonhan <jeonhan@student.42gyeongsan.kr    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/02/13 11:50:29 by jeonhan           #+#    #+#              #
#    Updated: 2026/11/19 12:21:14 by jeonhan          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME		= cub3D
NAME_BONUS	= cub3D_bonus

LIB_DIR		= ./lib

LIBFT_DIR	= $(LIB_DIR)/libft
LIBFT		= $(LIBFT_DIR)/libft.a

MLX_DIR		= $(LIB_DIR)/minilibx-linux
MLX			= $(MLX_DIR)/libmlx.a $(MLX_DIR)/libmlx_Linux.a

###############################Mandatory########################################
SRCS		= $(shell find srcs -name "*.c")
OBJS		= $(SRCS:.c=.o)
DEPS        = $(SRCS:.c=.d)

###############################Bonus############################################
SRCS_BONUS	= $(shell find srcs_bonus -name "*.c")
OBJS_BONUS	= $(SRCS_BONUS:.c=.o)
DEPS_BONUS  = $(SRCS_BONUS:.c=.d)

CC			= cc
CFLAGS		= -Wall -Wextra -Werror -I$(LIBFT_DIR) -I$(MLX_DIR) -Isrcs -MMD -MP -g
CFLAGS_BONUS= -Wall -Wextra -Werror -I$(LIBFT_DIR) -I$(MLX_DIR) -Isrcs_bonus -MMD -MP -g
LDFLAGS		= -lm -L$(LIBFT_DIR) -lft -L$(MLX_DIR) -lmlx -lXext -lX11 -lz

all: $(NAME)

$(NAME): $(OBJS) $(LIBFT) $(MLX)
	$(CC) $(CFLAGS) $(OBJS) $(LDFLAGS) -o $(NAME)

bonus: $(NAME_BONUS)

$(NAME_BONUS): $(OBJS_BONUS) $(LIBFT) $(MLX)
	$(CC) $(CFLAGS_BONUS) $(OBJS_BONUS) $(LDFLAGS) -o $(NAME_BONUS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

$(LIBFT):
	make -C $(LIBFT_DIR)

$(MLX):
	make -C $(MLX_DIR)

clean:
	rm -f $(OBJS) $(DEPS)
	rm -f $(OBJS_BONUS) $(DEPS_BONUS)
	make -C $(LIBFT_DIR) clean

fclean: clean
	rm -f $(NAME)
	rm -f $(NAME_BONUS)
	make -C $(LIBFT_DIR) fclean
	make -C $(MLX_DIR) clean

re: fclean all

-include $(DEPS)
-include $(DEPS_BONUS)

.PHONY: all clean fclean re bonus
