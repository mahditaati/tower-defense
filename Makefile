CXX = g++
CXXFLAGS = -Wall -std=c++17 
SFML_FLAGS = -lsfml-graphics -lsfml-window -lsfml-system

EXECUTABLE = game

SRC_DIR = src
SOURCES = $(wildcard $(SRC_DIR)/*.cpp)
HEADERS = $(wildcard $(SRC_DIR)/*.h)

OBJECTS = $(SOURCES:.cpp=.o)

all: $(EXECUTABLE)

$(EXECUTABLE): $(OBJECTS)
    $(CXX) $(CXXFLAGS) -o $@ $^ $(SFML_FLAGS)

$(SRC_DIR)/%.o: $(SRC_DIR)/%.cpp $(HEADERS)
    $(CXX) $(CXXFLAGS) -c $< -o $@

clean:
    rm -f $(EXECUTABLE) $(OBJECTS)

run: $(EXECUTABLE)
    ./$(EXECUTABLE)
