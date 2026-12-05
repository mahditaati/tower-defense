CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -O2
LDLIBS = -lsfml-graphics -lsfml-window -lsfml-audio -lsfml-system

ifdef SFML_DIR
CXXFLAGS += -I$(SFML_DIR)/include
LDFLAGS += -L$(SFML_DIR)/lib -Wl,-rpath,$(SFML_DIR)/lib
endif

SRC_DIR = src
BUILD_DIR = build
TARGET = tower-defense

SRCS = $(wildcard $(SRC_DIR)/*.cpp)
OBJS = $(patsubst $(SRC_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(SRCS))
DEPS = $(OBJS:.o=.d)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(TARGET) $(LDFLAGS) $(LDLIBS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf $(BUILD_DIR) $(TARGET)

-include $(DEPS)

.PHONY: all run clean
