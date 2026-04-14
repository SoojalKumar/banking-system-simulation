CXX := clang++
CXXFLAGS := -std=c++17 -Wall -Wextra -pedantic
TARGET := banking-system-simulation
SOURCES := $(wildcard src/*.cpp)

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)
