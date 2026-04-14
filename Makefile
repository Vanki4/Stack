.PHONY: all clean run

all: test

test: Vector.cpp list.cpp StackImplementation.cpp Stack.cpp
	g++ Vector.cpp Stack.cpp list.cpp StackImplementation.cpp -o test -L. -lStackTest 

clean:
	rm -rf test

run: all
	./test
