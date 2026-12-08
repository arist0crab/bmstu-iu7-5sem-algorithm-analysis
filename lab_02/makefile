SRC_DIR := src
INC_DIR := inc
TEST_DIR := tests
BUILD_DIR := build
RELEASE_DIR := release
TEST_BUILD_DIR := $(BUILD_DIR)/tests

SOURCES := $(wildcard $(SRC_DIR)/*.cpp)
OBJECTS := $(patsubst $(SRC_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(SOURCES))
TEST_SOURCES := $(wildcard $(TEST_DIR)/*.cpp)
TEST_OBJECTS := $(patsubst $(TEST_DIR)/%.cpp,$(TEST_BUILD_DIR)/%.o,$(TEST_SOURCES))
TEST_PROGRAM := $(TEST_BUILD_DIR)/unit_tests.exe
TESTED_OBJECTS := $(filter-out $(BUILD_DIR)/main.o,$(OBJECTS))
DEPENDENCIES := $(OBJECTS:.o=.d) $(TEST_OBJECTS:.o=.d)

CXX := g++
CXXFLAGS := -std=c++23 -O0 -Wall -Wextra -Wpedantic -Werror
CPPFLAGS := -I$(INC_DIR)

.PHONY: all app test clean

all: app

app: $(RELEASE_DIR)/app.exe

test: $(TEST_PROGRAM)
	$(TEST_PROGRAM)

$(RELEASE_DIR)/app.exe: $(OBJECTS) | $(RELEASE_DIR)
	$(CXX) $(LDFLAGS) $(OBJECTS) $(LDLIBS) -o $@

$(TEST_PROGRAM): $(TESTED_OBJECTS) $(TEST_OBJECTS) | $(TEST_BUILD_DIR)
	$(CXX) $(LDFLAGS) $^ $(LDLIBS) -o $@

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp | $(BUILD_DIR)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c $< -o $@

$(TEST_BUILD_DIR)/%.o: $(TEST_DIR)/%.cpp | $(TEST_BUILD_DIR)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c $< -o $@

$(BUILD_DIR) $(RELEASE_DIR) $(TEST_BUILD_DIR):
	mkdir -p $@

clean:
	rm -f $(OBJECTS) $(TEST_OBJECTS) $(DEPENDENCIES) $(RELEASE_DIR)/app.exe $(TEST_PROGRAM)

-include $(DEPENDENCIES)
