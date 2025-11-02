CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -I./include
LDFLAGS = -lsfml-graphics -lsfml-window -lsfml-system

TARGET = netrunner
SRC_DIR = src
OBJ_DIR = obj
SRCS = $(wildcard $(SRC_DIR)/*.cpp)
OBJS = $(SRCS:$(SRC_DIR)/%.cpp=$(OBJ_DIR)/%.o)

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c -o $@ $<

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

clean:
	rm -rf $(OBJ_DIR) $(TARGET)

run: $(TARGET)
	./$(TARGET)

install-deps:
	@echo "Installing SFML..."
	sudo apt-get update
	sudo apt-get install -y libsfml-dev

help:
	@echo "NetRunner - ASCII Cyberpunk Roguelike"
	@echo ""
	@echo "Commands:"
	@echo "  make              - Build the game"
	@echo "  make run          - Build and run"
	@echo "  make clean        - Clean build files"
	@echo "  make install-deps - Install SFML dependencies"
