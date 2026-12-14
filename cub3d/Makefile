# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: jeonhan <jeonhan@student.42gyeongsan.kr    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/02/13 11:50:29 by jeonhan           #+#    #+#              #
#    Updated: 2026/12/01 16:35:13 by jeonhan          ###   ########.fr        #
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
SRCS		= \
			srcs/parsing/parse_element.c \
			srcs/parsing/parse_map.c \
			srcs/parsing/parse_rgb.c \
			srcs/parsing/parse_util.c \
			srcs/parsing/parsing.c \
			srcs/parsing/valid_map_utils.c \
			srcs/parsing/valid_map.c \
			srcs/render/calc_dda.c \
			srcs/render/control.c \
			srcs/render/destroy_mlx_data.c \
			srcs/render/draw.c \
			srcs/render/handle_keys.c \
			srcs/render/init_mlx_data.c \
			srcs/util/handle_error.c \
			srcs/util/handle_time.c \
			srcs/util/handle_vector.c \
			srcs/util/str_arr_free.c \
			srcs/validate_arg/validate_arg.c \
			srcs/main.c
OBJS		= $(SRCS:.c=.o)
DEPS        = $(SRCS:.c=.d)

###############################Bonus############################################
SRCS_BONUS	= \
			srcs_bonus/parsing/parse_element_bonus.c \
			srcs_bonus/parsing/parse_map_bonus.c \
			srcs_bonus/parsing/parse_rgb_bonus.c \
			srcs_bonus/parsing/parse_util_bonus.c \
			srcs_bonus/parsing/parsing_bonus.c \
			srcs_bonus/parsing/valid_map_utils_bonus.c \
			srcs_bonus/parsing/valid_map_bonus.c \
			srcs_bonus/render/calc_dda_bonus.c \
			srcs_bonus/render/control_bonus.c \
			srcs_bonus/render/destroy_mlx_data_bonus.c \
			srcs_bonus/render/draw_bonus.c \
			srcs_bonus/render/handle_keys_bonus.c \
			srcs_bonus/render/init_mlx_data_bonus.c \
			srcs_bonus/util/handle_error_bonus.c \
			srcs_bonus/util/handle_time_bonus.c \
			srcs_bonus/util/handle_vector_bonus.c \
			srcs_bonus/util/str_arr_free_bonus.c \
			srcs_bonus/validate_arg/validate_arg_bonus.c \
			srcs_bonus/main_bonus.c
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

srcs/%.o: srcs/%.c
	$(CC) $(CFLAGS) -c $< -o $@

srcs_bonus/%.o: srcs_bonus/%.c
	$(CC) $(CFLAGS_BONUS) -c $< -o $@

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
