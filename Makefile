CXX = g++
CXXFLAGS = -pedantic-errors -std=c++11 -Wall -Wextra
TARGET = shelter_seconds
SRC = main.cpp game.cpp config.cpp event.cpp exploration.cpp
OBJ = $(SRC:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJ)

%.o: %.cpp game.h config.h event.h exploration.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET) src/*.o

.PHONY: all clean
