CXX = g++
CXXFLAGS = -Wall -std=c++17
LDFLAGS = -lncurses
TARGET = snake
SRC = main.cpp Game.cpp Snake.cpp Menu.cpp
OBJ = $(SRC:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJ) $(LDFLAGS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(TARGET) $(OBJ)

.PHONY: all clean
