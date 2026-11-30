CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Iinclude

avl: src/main.cpp src/AVLTree.cpp include/AVLTree.h
	$(CXX) $(CXXFLAGS) src/main.cpp src/AVLTree.cpp -o avl

run: avl
	./avl

clean:
	rm -f avl
