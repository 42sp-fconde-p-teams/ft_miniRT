NAME		= miniRT

CC			= cc
CFLAGS		= -Wall -Wextra -Werror -g

# Directories
SRC_DIR		= src
OBJ_DIR		= obj
LIBFT_DIR	= lib/libft
MLX_DIR		= lib/minilibx

INCLUDES	= -I./includes -I./lib/libft -I$(MLX_DIR)
LIBS		= -L./lib/libft -lft -L$(MLX_DIR) -lmlx -lXext -lX11 -lm

# Source files
SRC_FILES	= main.c \
				window/init_window.c \
				window/movement.c \
				window/close_window.c \
				parser/checker/check_extension.c \
				parser/checker/check_line.c \
				parser/checker/check_ambience.c \
				parser/checker/check_camera.c \
				parser/checker/check_light.c \
				parser/checker/check_sphere.c \
				parser/checker/check_plain.c \
				parser/checker/check_cylinder.c \
				parser/checker/check_rgb_val.c \
				parser/checker/check_coordinates.c \
				parser/checker/check_coordinates_in_range.c \
				parser/checker/check_double_in_range.c \
				parser/setter/set_ambience.c \
				parser/setter/set_camera.c \
				parser/setter/set_light.c \
				parser/setter/set_sphere.c \
				parser/setter/set_plain.c \
				parser/setter/set_cylinder.c \
				engine/vector.c \
				engine/vector_utils.c \
				engine/vector_product.c \
				engine/ray.c \
				engine/sphere.c \
				engine/pixel.c \
				engine/plane.c \
				engine/cylinder.c \
				engine/render_cylinder.c \
				engine/render.c \
				engine/shadow.c \
				engine/light.c \
				engine/light_utils.c \
				parser/reader/read_file.c \
				utils/ft_atod.c \
				utils/ft_count_split_elements.c \
				utils/ft_double_equals.c \
				utils/ft_double_greater_than.c \
				utils/ft_double_less_than.c \
				utils/ft_is_double.c \
				utils/ft_is_int.c \
				utils/ft_free_double_ptr.c \
				utils/free_scene.c


SRCS		= $(addprefix $(SRC_DIR)/, $(SRC_FILES))
OBJS		= $(addprefix $(OBJ_DIR)/, $(SRC_FILES:.c=.o))

# Colors
GREEN		= \033[0;32m
RED			= \033[0;31m
BLUE		= \033[0;34m
RESET		= \033[0m

all: $(NAME)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@ -g3
	@echo "$(GREEN)Compiled: $<$(RESET)"

$(NAME): $(OBJS)
	@if [ ! -f $(LIBFT_DIR)/libft.a ]; then \
		echo "$(BLUE)Building libft...$(RESET)"; \
		$(MAKE) -s -C $(LIBFT_DIR); \
	fi
	@if [ ! -f $(MLX_DIR)/libmlx.a ]; then \
		echo "$(BLUE)Building minilibx...$(RESET)"; \
		$(MAKE) -s -C $(MLX_DIR) > /dev/null; \
	fi
	@$(CC) $(CFLAGS) $(OBJS) $(LIBS) -o $(NAME)
	@echo "$(GREEN)✓ FT_miniRT compiled successfully!$(RESET)"

unit-tests:
	@$(MAKE) -C ./tests

clean:
	@$(MAKE) -s --no-print-directory -C $(LIBFT_DIR) clean
	@$(MAKE) -s --no-print-directory -C $(MLX_DIR) clean > /dev/null
	@rm -rf $(OBJ_DIR)
	@$(MAKE) -s --no-print-directory clean -C ./tests
	@echo "$(RED)Object files removed$(RESET)"

fclean: clean
	@make -s --no-print-directory -C $(LIBFT_DIR) fclean
	@rm -f $(NAME)
	@rm -rf ./test/test_report.log
	@$(MAKE) fclean -C ./tests
	@echo "$(RED)Executable removed$(RESET)"

tester: CFLAGS += -DTESTER
tester: re
	@echo "$(GREEN)✓ FT_miniRT compiled for tester mode!$(RESET)"

val:
	@valgrind \
			--leak-check=full \
			--show-leak-kinds=all \
			--track-origins=yes \
			--trace-children=yes \
			--track-fds=yes		\
			--trace-children-skip='/bin/,/sbin/,/usr/bin/*' \
			./$(NAME) $(FILE)

norminette:
	@norminette src/* includes/*.h

re: fclean all

.PHONY: all clean fclean re tester
