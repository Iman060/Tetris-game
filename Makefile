# Makefile for TETRIS (C++ OpenGL / FreeGLUT)

CXX = g++
CXXFLAGS = -O2 -Wall -std=c++11
TARGET = Tetris.exe

# Windows libraries
LIBS = -lfreeglut -lopengl32 -lglu32

# Source files
SRCS = tetris.cpp
OBJS = $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $(TARGET) $(LIBS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)
