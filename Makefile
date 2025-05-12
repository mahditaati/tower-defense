CXX = g++
CXXFLAGS = -Wall -std=c++17 # Or your preferred C++ standard
SFML_FLAGS = -lsfml-graphics -lsfml-window -lsfml-system

EXECUTABLE = game

SOURCES = main.cpp gameBoard.cpp topLevel.cpp attack.cpp
HEADERS = attack.h waveConfigs.h topLevel.h gameBoard.h general.h main.h #defence.h 

OBJECTS = $(SOURCES:.cpp=.o)

all: $(EXECUTABLE)

$(EXECUTABLE): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(SFML_FLAGS)

%.o: %.cpp $(HEADERS) # Headers are dependencies for object files
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(EXECUTABLE) $(OBJECTS)

run: $(EXECUTABLE)
	./$(EXECUTABLE)
