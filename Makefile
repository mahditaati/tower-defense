# Makefile for the game

# Compiler
CXX = g++

# Compiler flags
CXXFLAGS = -Wall -std=c++20 # Add -g for debugging if needed

# Source files
SRCS = main.cpp gameBoard.cpp # attack.cpp defence.cpp # Add attack.cpp and defence.cpp
# Header files
HDRS = main.h gameBoard.h general.h # attack.h defence.h # Add attack.h and defence.h

# Executable name
TARGET = game

# Object files
OBJS = $(SRCS:.cpp=.o)

# SFML settings (adjust these based on your system)
SFML_LIBS = -lsfml-graphics -lsfml-window -lsfml-system # Add other SFML modules if needed

# Default rule: Build the executable
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS) $(SFML_FLAGS)

# Rule for compiling object files (.o) from source files (.cpp)
%.o: %.cpp $(HDRS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean rule: Remove object files and the executable
clean:
	rm -f $(OBJS) $(TARGET)

# Phony targets: Not actual files, but commands
.PHONY: all clean

all: $(TARGET)
