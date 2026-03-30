CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic
TARGET = shelter_seconds
SRC = main.cpp game.cpp
OBJ = $(SRC:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJ)

%.o: %.cpp game.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET) src/*.o

.PHONY: all clean
