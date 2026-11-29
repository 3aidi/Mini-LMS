CXX      ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -O2

TARGET := student-management

.PHONY: all run clean

all: $(TARGET)

$(TARGET): main.cpp $(wildcard *.h)
	$(CXX) $(CXXFLAGS) -o $@ main.cpp

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)
