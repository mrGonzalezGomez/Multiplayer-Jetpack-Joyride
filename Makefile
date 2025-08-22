##
## EPITECH PROJECT, 2024
## B-NWP-400-MPL-4-1-jetpack-swann.peri-lunal
## File description:
## Makefile
##

CC = g++
CFLAGS = -I. -I./Includes/Client -I./Includes/Utils -std=c++20
SFML = -lsfml-graphics -lsfml-window -lsfml-system -lsfml-network -lsfml-audio
LDFLAGS = 
SRC_DIR = .
BUILD_DIR = build

SERVER_SRC = $(SRC_DIR)/Server.cpp $(SRC_DIR)/LoadConfig.cpp $(SRC_DIR)/MapBuilder.cpp $(SRC_DIR)/Logger.cpp $(SRC_DIR)/Debugger.cpp
CLIENT_TEST_SRC = Src/Client/*.cpp Src/Utils/*.cpp $(SRC_DIR)/LoadConfig.cpp $(SRC_DIR)/Logger.cpp $(SRC_DIR)/Debugger.cpp
SERVER_BIN = $(BUILD_DIR)/jetpack_server
CLIENT_BIN = $(BUILD_DIR)/jetpack_client

COLOR_RESET = \033[0m
COLOR_GREEN = \033[32m
COLOR_YELLOW = \033[33m
COLOR_BLUE = \033[34m

all: server client
	@echo "$(COLOR_GREEN)> Built all components successfully!$(COLOR_RESET)"

$(BUILD_DIR):
	@mkdir -p $(BUILD_DIR)

server: $(SERVER_SRC) | $(BUILD_DIR)
	@echo "$(COLOR_BLUE)> Building server...$(COLOR_RESET)"
	@$(CC) $(CFLAGS) -o $(SERVER_BIN) $(SERVER_SRC) $(LDFLAGS) $(SFML)
	@echo "$(COLOR_GREEN)> Server built successfully!$(COLOR_RESET)"
	@cp $(BUILD_DIR)/jetpack_server .
	@echo "$(COLOR_GREEN)> Server copied to root directory!$(COLOR_RESET)"

client: $(CLIENT_TEST_SRC) | $(BUILD_DIR)
	@echo "$(COLOR_BLUE)> Building client only...$(COLOR_RESET)"
	@$(CC) $(CFLAGS) -o $(BUILD_DIR)/jetpack_client $^ $(LDFLAGS) $(SFML)
	@echo "$(COLOR_GREEN)> Client built successfully!$(COLOR_RESET)"
	@cp $(BUILD_DIR)/jetpack_client .
	@echo "$(COLOR_GREEN)> Client copied to root directory!$(COLOR_RESET)"

clean:
	@echo "$(COLOR_YELLOW)> Cleaning build directory...$(COLOR_RESET)"
	@rm -rf $(BUILD_DIR)
	@echo "$(COLOR_GREEN)> Build directory cleaned successfully!$(COLOR_RESET)"

fclean: clean
	@echo "$(COLOR_YELLOW)> Performing full clean...$(COLOR_RESET)"
	@rm -f jetpack_server jetpack_client
	@echo "$(COLOR_GREEN)> Full clean performed successfully!$(COLOR_RESET)"

re: fclean all

.PHONY: all clean fclean re