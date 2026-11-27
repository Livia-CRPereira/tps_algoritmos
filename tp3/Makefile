CXX ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -Wpedantic
TARGET := tp03
SRCS := $(wildcard src/*.cpp)

.PHONY: all test clean

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET)

test: $(TARGET)
	./test.sh ./$(TARGET)

clean:
	rm -f $(TARGET)
