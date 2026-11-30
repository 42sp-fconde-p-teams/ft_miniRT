CC          = cc
CFLAGS      = -g3 -Wextra -Werror -Wall
LIBFT_DIR   = ../lib/libft
LIBFT       = $(LIBFT_DIR)/libft.a
MLX_DIR			= ../lib/minilibx
MLX					= $(MLX_DIR)/libmlx_Linux.a

# IMPORTANTE: Garanta que nenhum desses arquivos tenha uma função main()
C_FILES			= ../src/window/close_window.c \
					../src/window/movement.c \
					../src/parser/checker/check_extension.c \
					../src/parser/checker/check_line.c \
					../src/parser/checker/check_ambience.c \
					../src/parser/checker/check_camera.c \
					../src/parser/checker/check_light.c \
					../src/parser/checker/check_sphere.c \
					../src/parser/checker/check_plain.c \
					../src/parser/checker/check_cylinder.c \
					../src/parser/checker/check_rgb_val.c \
					../src/parser/checker/check_coordinates.c \
					../src/parser/checker/check_coordinates_in_range.c \
					../src/parser/checker/check_double_in_range.c \
					../src/parser/setter/set_ambience.c \
					../src/parser/setter/set_camera.c \
					../src/parser/setter/set_light.c \
					../src/parser/setter/set_sphere.c \
					../src/parser/setter/set_plain.c \
					../src/parser/setter/set_cylinder.c \
					../src/engine/vector.c \
					../src/engine/vector_utils.c \
					../src/engine/vector_product.c \
					../src/engine/ray.c \
					../src/engine/sphere.c \
					../src/engine/pixel.c \
					../src/engine/plane.c \
					../src/engine/cylinder.c \
					../src/engine/render.c \
					../src/engine/render_cylinder.c \
					../src/engine/shadow.c \
					../src/engine/light.c \
					../src/engine/light_utils.c \
					../src/parser/reader/read_file.c \
					../src/utils/ft_atod.c \
					../src/utils/ft_count_split_elements.c \
					../src/utils/ft_double_equals.c \
					../src/utils/ft_double_greater_than.c \
					../src/utils/ft_double_less_than.c \
					../src/utils/ft_is_double.c \
					../src/utils/ft_is_int.c \
					../src/utils/ft_free_double_ptr.c \
					../src/utils/free_scene.c

UTILS				= utils/test_log.c utils/capture_stdout.c

LIBS				= $(LIBFT) -ldl $(MLX) -lXext -lX11 -lm # -glfw -pthread -lm
HEADERS			= -I. -I$(LIBFT_DIR) -I$(TEST_DIR) -I..

							# Tests section
							TEST_DIR		= ./
							TEST_SRCS		= $(TEST_DIR)/test-close_window.c \
												$(TEST_DIR)/test-check_extension.c \
												$(TEST_DIR)/test-check_ambience.c \
												$(TEST_DIR)/test-check_camera.c \
												$(TEST_DIR)/test-check_light.c \
												$(TEST_DIR)/test-check_sphere.c \
												$(TEST_DIR)/test-check_plain.c \
												$(TEST_DIR)/test-check_cylinder.c \
												$(TEST_DIR)/test-check_double_in_range.c \
												$(TEST_DIR)/test-check_rgb_val.c \
												$(TEST_DIR)/test-check_coordinates.c \
												$(TEST_DIR)/test-set_ambience.c \
												$(TEST_DIR)/test-set_sphere.c \
												$(TEST_DIR)/test-basic_vectors.c \
												$(TEST_DIR)/test-ft_atod.c \
												$(TEST_DIR)/test-product_vectors.c \
												$(TEST_DIR)/test-ft_is_double.c \
												$(TEST_DIR)/test-ft_is_int.c \
												$(TEST_DIR)/test-intersect_plane.c \
												$(TEST_DIR)/test-ray.c \
												$(TEST_DIR)/test-sphere.c \
												$(TEST_DIR)/test-cylinder.c \
												$(TEST_DIR)/test-pixel.c \
												$(TEST_DIR)/test-render.c \
												$(TEST_DIR)/test-render_cylinder.c \
												$(TEST_DIR)/test-shadow.c \
												$(TEST_DIR)/test-light.c \
												$(TEST_DIR)/test-light_utils.c \
												$(TEST_DIR)/test-movement.c

TEST_BINS		= $(TEST_SRCS:.c=.out)
REPORT_LOG	= test_report.log

# Alvo principal de teste
test: $(LIBFT) $(MLX)
	@rm -f $(REPORT_LOG)
	@echo "TEST REPORT - $(shell date)" > $(REPORT_LOG)
	@echo "------------------------------------------" >> $(REPORT_LOG)
	@# Run binaries ignoring errors for the jog to keep running
	-@$(MAKE) run_test_bins --no-print-directory
	@# Final summary processing
	@TOTAL=$$(grep -c "Case:" $(REPORT_LOG)); \
	PASSED=$=$$(grep -c "\[PASS\]" $(REPORT_LOG)); \
	FAILS=$$(grep -c "\[FAIL\]" $(REPORT_LOG)); \
	ERRORS=$$(grep -c "\[ERROR\]" $(REPORT_LOG)); \
	echo "" >> $(REPORT_LOG); \
	echo "==========================================" >> $(REPORT_LOG); \
	echo "📊 Summary:" >> $(REPORT_LOG); \
	echo "  Total cases:  $$TOTAL" >> $(REPORT_LOG); \
	echo "  ✅ Pass:      $$PASSED" >> $(REPORT_LOG); \
	echo "  ❌ Fail:      $$FAILS" >> $(REPORT_LOG); \
	echo "  ⚠️  Errors:    $$ERRORS" >> $(REPORT_LOG); \
	echo "==========================================" >> $(REPORT_LOG); \
	cat $(REPORT_LOG); \
	if grep -qE "\[FAIL\]|\[ERROR\]" $(REPORT_LOG); then \
		echo "\033[0;31m\n[!] Test suite failed.\033[0m"; \
		exit 1; \
	else \
		echo "\033[0;32m\n[+] Test suite passed successfully.\033[0m"; \
		exit 0; \
	fi

single: $(LIBFT) $(MLX)
	@echo "Compiling individual test file for: $(T)"
	$(CC) $(CFLAGS) $(C_FILES) $(UTILS) test-$(T).c $(HEADERS) $(LIBS) -o unit_test.out

run_test_bins: $(TEST_BINS)

# Regra de compilação e execução por arquivo
$(TEST_DIR)/%.out: $(TEST_DIR)/%.c
	@# Tries to compile. If fail, log it to log file.
	@$(CC) $(CFLAGS) $(C_FILES) $(UTILS) $< $(HEADERS) $(LIBS) -o $@ >> $(REPORT_LOG) 2>&1 || \
		(echo "\nFile: $<" >> $(REPORT_LOG) && \
		 echo "      [ERROR] Compilation failed" >> $(REPORT_LOG) && exit 0)
	@# If binary was created, runs it and cleans it
	@if [ -f $@ ]; then \
		echo "\nFile: $<" >> $(REPORT_LOG); \
		./$@ || true; \
		rm -f $@; \
	fi

$(LIBFT):
	@$(MAKE) -C $(LIBFT_DIR) --no-print-directory

$(MLX):
	@$(MAKE) -C $(MLX_DIR) --no-print-directory

clean:
	@$(MAKE) -C $(LIBFT_DIR) clean --no-print-directory
	@$(MAKE) -C $(MLX_DIR) clean --no-print-directory
	rm -f *.out

fclean: clean
	@rm -rf minishell $(REPORT_LOG)
	@$(MAKE) -C $(LIBFT_DIR) fclean --no-print-directory
	@$(MAKE) -C $(MLX_DIR) fclean --no-print-directory

.PHONY: test run_test_bins clean fclean
