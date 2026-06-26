CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -O2

all: coder keyTest

coder: coder.cpp KeyT.cpp KeyT.h
	$(CXX) $(CXXFLAGS) coder.cpp KeyT.cpp -o coder

keyTest: keyTest.cpp KeyT.cpp KeyT.h
	$(CXX) $(CXXFLAGS) keyTest.cpp KeyT.cpp -o keyTest

clean:
	rm -f coder keyTest *.o *.gch
