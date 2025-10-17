all:
	g++ -std=c++17 -g main.cpp snake.cpp input.cpp snake_map.cpp -o snake -lpthread