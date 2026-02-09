#pragma once

#include<vector>
#include <stack>
#include<windows.h>
using std::vector;
using std::stack;
using std::pair;

class Maze
{
public:
	Maze(int height, int width);
	void draw(); 
	void play();
	char start_char;
	char end_char;
	char player;
	void set_game();
	void congrats();

private:
	void build_maze();
	int random_odd_number(int minimum, int maximum);
	pair<int, int> random_odd_coordinate();
	void build_path();
	void is_there_a_valid_direction(bool& up, bool& left, bool& down, bool& right);
	bool is_it_a_valid_direction(bool& const up, bool& const left, bool& const down, bool& const right,int const direction);
	void dig_segment_path(int direction);
	int get_key();
	void erase_trail(int column, int row);
	int get_random_direction();
	const int height;
	const int width;
	pair<int, int> transfer;
	pair<int, int> current_location;
	pair<int, int> start_location;
	pair<int, int> end_location;
	pair<int, int> player_location;
	stack <pair<int,int>> stack;
	
	int const minimum = 1;
	
	vector <vector<char>> graph;
	const char WALL = (char)219;
};

