CXX = g++

CFLAGS = -c -Wall -Werror -Wextra -I./headers

all: rt

rt: main.o
	$(CXX) -o rt main.o

main.o: main.cpp
	$(CXX) $(CFLAGS) main.cpp

clean:
	rm rt
