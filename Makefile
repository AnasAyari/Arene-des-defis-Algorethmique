# compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -O2 -I./include
LDFLAGS = -lgdi32 -luser32 -lkernel32 -mwindows

# directories
SRC_DIR = src
CHALLENGE_DIR = challenges
BUILD_DIR = build
DATA_DIR = data

# source files
MAIN_SOURCES = $(SRC_DIR)/main.c $(SRC_DIR)/common.c $(SRC_DIR)/ui.c
CHALLENGE_SOURCES = $(CHALLENGE_DIR)/compte_bon.c $(CHALLENGE_DIR)/mastermind.c \
                    $(CHALLENGE_DIR)/robot.c $(CHALLENGE_DIR)/sorting.c \
                    $(CHALLENGE_DIR)/maze.c

ALL_SOURCES = $(MAIN_SOURCES) $(CHALLENGE_SOURCES)

# object files
MAIN_OBJECTS = $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(MAIN_SOURCES))
CHALLENGE_OBJECTS = $(patsubst $(CHALLENGE_DIR)/%.c,$(BUILD_DIR)/%.o,$(CHALLENGE_SOURCES))
ALL_OBJECTS = $(MAIN_OBJECTS) $(CHALLENGE_OBJECTS)

# output executable
TARGET = Arena.exe

# default target
all: $(BUILD_DIR) $(DATA_DIR) $(TARGET)

# create build directory
$(BUILD_DIR):
	@mkdir -p $(BUILD_DIR)

# create data directory
$(DATA_DIR):
	@mkdir -p $(DATA_DIR)

# link executable
$(TARGET): $(ALL_OBJECTS)
	$(CC) $(ALL_OBJECTS) -o $@ $(LDFLAGS)
	@echo "Build complete: $(TARGET)"

# compile main sources
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

# compile challenge sources
$(BUILD_DIR)/%.o: $(CHALLENGE_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

# clean build files
clean:
	rm -rf $(BUILD_DIR)
	rm -f $(TARGET)
	@echo "Clean complete"

# clean everything including data
cleanall: clean
	rm -rf $(DATA_DIR)
	@echo "Full clean complete"

# run the application
run: $(TARGET)
	./$(TARGET)

# rebuild
rebuild: clean all

.PHONY: all clean cleanall run rebuild
