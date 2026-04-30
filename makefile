# claim some variables to simplify the program
CXX = g++
CXXFLAGS = -pedantic-errors -std=c++11 -Wall -Wextra
TARGET = shelter_seconds
TEXT_FILES = *.txt

SRCS = main.cpp game.cpp player.cpp config.cpp event.cpp exploration.cpp save.cpp scavenging.cpp
OBJ = $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJ)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

main.o: main.cpp game.h player.h config.h
game.o: game.cpp game.h config.h event.h exploration.h player.h save.h
player.o: player.cpp player.h config.h
config.o: config.cpp config.h
event.o: event.cpp event.h game.h
exploration.o: exploration.cpp exploration.h game.h player.h
save.o: save.cpp save.h game.h
scavenging.o: scavenging.cpp scavenging.h game.h

clean:
	rm -f $(OBJ) $(TARGET) $(TEXT_FILES)
  
.PHONY: all clean
