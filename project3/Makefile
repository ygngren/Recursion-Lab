# COMP 205 - Project 3: Recursion Lab
#   make        -> builds ./recursion_lab
#   make clean  -> removes object files and the executable

CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
TARGET   = recursion_lab
OBJS     = main.o lab.o recursion.o iterative.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

main.o: main.cpp lab.h
	$(CXX) $(CXXFLAGS) -c main.cpp

lab.o: lab.cpp lab.h recursion.h iterative.h
	$(CXX) $(CXXFLAGS) -c lab.cpp

recursion.o: recursion.cpp recursion.h
	$(CXX) $(CXXFLAGS) -c recursion.cpp

iterative.o: iterative.cpp iterative.h
	$(CXX) $(CXXFLAGS) -c iterative.cpp

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
