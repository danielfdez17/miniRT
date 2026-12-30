# ── miniRT

NAME = miniRT

MINIRT := $(BLUE)[$(NAME)]$(RESET)

MAKEFLAGS += --no-print-directory

CXX =	cc

CXXFLAGS = -Wall -Wextra -Werror -g3 -fsanitize=address -MMD -MP

PRINT ?= 0
CXXFLAGS += -DPRINT=$(PRINT)

INC = -I ./inc/

OBJ_DIR = ./src/obj/

HEADERS_DIR = ./inc/headers

LIBFT = ./inc/libft/libft.a
MLX42 = ./inc/MLX42/build/libmlx42.a
MLXDIR = ./inc/MLX42/

LDFLAGS += -L ./inc/libft

LDLIBS += -lft -lm

HEADERS	= -I include -I ./libft/inc/ -I ./inc/ -I ./inc/headers/ -I ./inc/MLX42/include/MLX42/
LIBX42_FLAGS	=	-I include -ldl -lglfw

SRC_DIR			= src/
SRC_SRCS		= $(addprefix $(SRC_DIR), \
					main.c \
				)

SRCS 			= $(SRC_SRCS)

OBJS = $(addprefix $(OBJ_DIR), $(notdir $(SRCS:.c=.o)))
# .d files to avoid recompiling the whole app when a header file is modified
DEPS = $(addprefix $(OBJ_DIR), $(notdir $(SRCS:.c=.d)))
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
	@$(CXX) $(CXXFLAGS) $(INC) $(OBJS) -o $(NAME)
	@$(CXX) $(CXXFLAGS) $(LDFLAGS) $(HEADERS) -o $(NAME) $(OBJS) $(MLX42) $(LIBX42_FLAGS) $(LDLIBS)

$(OBJ_DIR)%.o: $(SRC_DIR)%.c
	@mkdir -p $(OBJ_DIR)
	@$(CXX) $(CXXFLAGS) $(HEADERS) -c $< -o $@

$(LIBFT):
	@$(MAKE) -C $(dir $(LIBFT))

$(MLX42):
	@cmake $(MLXDIR) -B $(MLXDIR)/build && make -C $(MLXDIR)/build -j4

.PHONY: clean
clean: ## Removes the object and dependency files
	@$(PRINT_BANNER) "Removing object and dependency files"
	@rm -f $(OBJS) $(DEPS)
	@$(MAKE) -C $(dir $(LIBFT)) clean
	@$(PRINT_SUCCESS) "$(MINIRT) Object and dependency files removed"

.PHONY: fclean
fclean:	## Removes the object, dependency and executable files
	@$(MAKE) -S clean
	@rm -f $(NAME)
	@$(MAKE) -C $(dir $(LIBFT)) fclean
	@$(PRINT_SUCCESS) "$(MINIRT) Executable file removed"

.PHONY: re
re: ## Rebuilds the whole program
	@$(PRINT_BANNER) "Rebuilding $(NAME)"
	@$(MAKE) fclean
	@$(MAKE) -C $(dir $(LIBFT)) all
	@$(MAKE) all
	@$(PRINT_SUCCESS) "$(MINIRT) rebuilt"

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