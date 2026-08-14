all:
	g++ -std=c++17 manage1.cpp -o manage1
	g++ -std=c++17 test2.cpp -o test2

run: all
	./manage1

clean:
	rm -f manage1 test2 database.o
