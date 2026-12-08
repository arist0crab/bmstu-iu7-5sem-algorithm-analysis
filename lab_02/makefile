SRC_DIR := src
INC_DIR := inc
BUILD_DIR := build
RELEASE_DIR := release

SOURCES := $(wildcard $(SRC_DIR)/*.cpp)
OBJECTS := $(patsubst $(SRC_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(SOURCES))
DEPENDENCIES := $(OBJECTS:.o=.d)

CXX := g++
CXXFLAGS := -std=c++23 -O0 -Wall -Wextra -Wpedantic -Werror
CPPFLAGS := -I$(INC_DIR)

.PHONY: all app clean

all: app

app: $(RELEASE_DIR)/app.exe

$(RELEASE_DIR)/app.exe: $(OBJECTS) | $(RELEASE_DIR)
	$(CXX) $(LDFLAGS) $(OBJECTS) $(LDLIBS) -o $@

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp | $(BUILD_DIR)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c $< -o $@

$(BUILD_DIR) $(RELEASE_DIR):
	mkdir -p $@

clean:
	rm -f $(OBJECTS) $(DEPENDENCIES) $(RELEASE_DIR)/app.exe

-include $(DEPENDENCIES)
