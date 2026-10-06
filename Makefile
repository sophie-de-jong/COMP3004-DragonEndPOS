CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra

SRC_DIR = src
TEST_DIR = tests
OUT_DIR = out

TARGET = $(OUT_DIR)/app
TEST_TARGET = $(OUT_DIR)/tests

SOURCES = $(wildcard $(SRC_DIR)/*.cpp)
OBJECTS = $(patsubst $(SRC_DIR)/%.cpp,$(OUT_DIR)/%.o,$(SOURCES))

TEST_SOURCES = $(wildcard $(TEST_DIR)/*.cpp)
TEST_OBJECTS = $(patsubst $(TEST_DIR)/%.cpp,$(OUT_DIR)/test_%.o,$(TEST_SOURCES))


.PHONY: all build install test clean

all: build

build: $(TARGET)

$(TARGET): $(OBJECTS) | $(OUT_DIR)
	$(CXX) $(CXXFLAGS) $(OBJECTS) -o $(TARGET)

$(OUT_DIR)/%.o: $(SRC_DIR)/%.cpp | $(OUT_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OUT_DIR):
	mkdir -p $(OUT_DIR)


install: build
	mkdir -p $(OUT_DIR)/install
	cp $(TARGET) $(OUT_DIR)/install/


test: $(TEST_TARGET)
	./$(TEST_TARGET)

$(TEST_TARGET): $(TEST_OBJECTS) | $(OUT_DIR)
	$(CXX) $(CXXFLAGS) $(TEST_OBJECTS) -o $(TEST_TARGET)

$(OUT_DIR)/test_%.o: $(TEST_DIR)/%.cpp | $(OUT_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@


clean:
	rm -rf $(OUT_DIR)
