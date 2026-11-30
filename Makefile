CXX      = g++
CXXFLAGS = -Wall -Wextra -std=c++11 -Iinclude
TARGET   = game.exe
SRCS     = $(wildcard src/*.cpp)
OBJS     = $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	-cmd /c del /Q $(subst /,\,$(OBJS)) $(TARGET)

.PHONY: all clean