CXX ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -pedantic
BUILD_DIR := build

.PHONY: all student clean

all: student

# Build and run the student self-test against src/lru_cache.h.
student: $(BUILD_DIR)/test_student
	./$(BUILD_DIR)/test_student

$(BUILD_DIR)/test_student: test/test_student.cpp test/test_util.hpp src/lru_cache.h
	@mkdir -p $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -I. test/test_student.cpp -o $@

clean:
	rm -rf $(BUILD_DIR) Testing
