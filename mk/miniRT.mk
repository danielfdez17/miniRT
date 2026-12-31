# ── miniRT

NAME = miniRT

MINIRT := $(BLUE)[$(NAME)]$(RESET)

MAKEFLAGS += --no-print-directory

CXX = cc

CXXFLAGS = -Wall -Wextra -Werror -MMD -MP
ifeq ($(SANITIZE),1)
CXXFLAGS += -g3 -fsanitize=address
endif
ifeq ($(BONUS),1)
CXXFLAGS += -D BONUS
endif

INC = -I ./inc/

OBJ_DIR = ./src/obj/

HEADERS_DIR = ./inc/headers

LIBFT = ./inc/libft/libft.a
MLX42 = ./inc/MLX42/build/libmlx42.a
MLXDIR = ./inc/MLX42/

LDFLAGS += -L ./inc/libft

LDLIBS += -lft -lm

HEADERS = -I ./inc/headers/ -I ./inc/libft/inc/ -I ./inc/MLX42/include/MLX42/
LIBX42_FLAGS = -ldl -lglfw

SRC_DIR = src/

MANDATORY_SRCS = \
	main.c \
	error/error.c \
	utils/str_utils.c \
	utils/split_ws.c \
	utils/math_utils.c \
	vector/vec_new.c \
	vector/vec_ops.c \
	vector/vec_extra.c \
	color/color.c \
	parser/parse_args.c \
	parser/parse_file.c \
	parser/parse_float.c \
	parser/parse_int.c \
	parser/parse_rgb.c \
	parser/parse_vec.c \
	parser/parse_ambient.c \
	parser/parse_camera.c \
	parser/parse_sphere.c \
	parser/parse_plane.c \
	parser/parse_cylinder.c \
	scene/scene_init.c \
	scene/scene_add.c \
	scene/scene_free.c \
	intersect/quadratic.c \
	intersect/hit_sphere.c \
	intersect/hit_plane.c \
	intersect/hit_cylinder.c \
	intersect/hit_cyl_cap.c \
	intersect/hit_scene.c \
	camera/camera.c \
	light/shadow.c \
	render/render.c \
	mlx/window.c

MANDATORY_ONLY = \
	parser/parse_line.c \
	parser/parse_light.c \
	parser/parse_material.c \
	intersect/hit_object.c \
	light/shade.c

BONUS_SRCS = \
	bonus/parse_line_bonus.c \
	bonus/parse_light_bonus.c \
	bonus/parse_material_bonus.c \
	bonus/parse_cone_bonus.c \
	bonus/hit_object_bonus.c \
	bonus/hit_cone_bonus.c \
	bonus/hit_cone_cap_bonus.c \
	bonus/checker_bonus.c \
	bonus/bump_bonus.c \
	bonus/bump_apply_bonus.c \
	bonus/shade_bonus.c

ifeq ($(BONUS),1)
SRC_LIST = $(MANDATORY_SRCS) $(BONUS_SRCS)
else
SRC_LIST = $(MANDATORY_SRCS) $(MANDATORY_ONLY)
endif

SRCS = $(addprefix $(SRC_DIR), $(SRC_LIST))

OBJS = $(addprefix $(OBJ_DIR), $(SRC_LIST:.c=.o))
DEPS = $(OBJS:.o=.d)
-include $(DEPS)

RM = /bin/rm -rf

SILENT = --silent
NOPRINT += --no-print-directory

.PHONY: all
all: ## Compiles the whole program
	@$(PRINT_BANNER) "Compiling the $(NAME) program"
	@$(MAKE) $(SILENT) obj
	@$(MAKE) $(SILENT) $(MLX42)
	@$(MAKE) $(SILENT) $(LIBFT)
	@$(MAKE) $(SILENT) $(NAME)
	@$(PRINT_SUCCESS) "$(MINIRT) successfully compiled"

.PHONY: obj
obj: ## Creates a folder for the .o and .d files
	@mkdir -p $(OBJ_DIR)

$(NAME): $(OBJS)
	@$(CXX) $(CXXFLAGS) -o $(NAME) $(OBJS) $(MLX42) $(LIBX42_FLAGS) $(LDFLAGS) $(LDLIBS)

$(OBJ_DIR)%.o: $(SRC_DIR)%.c
	@mkdir -p $(dir $@)
	@$(CXX) $(CXXFLAGS) $(HEADERS) -c $< -o $@

$(LIBFT):
	@$(MAKE) -C $(dir $(LIBFT)) all

$(MLX42):
	@cmake $(MLXDIR) -B $(MLXDIR)/build && make -C $(MLXDIR)/build -j4

.PHONY: clean
clean: ## Removes the object and dependency files
	@$(PRINT_BANNER) "Removing object and dependency files"
	@$(RM) $(OBJ_DIR)
	@$(MAKE) -C $(dir $(LIBFT)) clean
	@$(PRINT_SUCCESS) "$(MINIRT) Object and dependency files removed"

.PHONY: fclean
fclean: ## Removes the object, dependency and executable files
	@$(MAKE) clean
	@$(RM) $(NAME)
	@$(MAKE) -C $(dir $(LIBFT)) fclean
	@$(PRINT_SUCCESS) "$(MINIRT) Executable file removed"

.PHONY: re
re: ## Rebuilds the whole program
	@$(PRINT_BANNER) "Rebuilding $(NAME)"
	@$(MAKE) fclean
	@$(MAKE) all
	@$(PRINT_SUCCESS) "$(MINIRT) rebuilt"

.PHONY: bonus
bonus: ## Compiles the program with bonus features
	@$(MAKE) BONUS=1 fclean
	@$(MAKE) BONUS=1 all

.PHONY: run
run: ## Runs the executable
	@$(PRINT_BANNER) "Executing $(NAME)"
	./$(NAME)
	@$(PRINT_SUCCESS) "$(MINIRT) See you soon!"

.PHONY: norminette
norminette: ## Checks the code with Norminette
	@$(PRINT_BANNER) "Executing norminette"
	@$(MAKE) -C $(dir $(LIBFT)) norminette
	@norminette $(SRC_DIR) $(HEADERS_DIR)
	@$(PRINT_SUCCESS) "$(MINIRT) Norminette passed!"
