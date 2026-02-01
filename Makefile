# Makefile para Fibonacci 2048

CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra
LIBS = -lncurses
TARGET = fibonacci
SRC = fibonacci_poo.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC) $(LIBS)

clean:
	rm -f $(TARGET) mejor_puntaje.dat partida.sav

run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run
