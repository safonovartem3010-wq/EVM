program: main.o program.o
	g++ main.o program.o -o program

main.o: main.cpp program.h
	g++ -c main.cpp

program.o: program.cpp program.h
	g++ -c program.cpp
